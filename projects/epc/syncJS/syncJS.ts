declare var syncPort: string;

interface SyncedItem {
    table: string,
    uuid: string,
    state: any
}

type Callback = (table: string, uuid: string, state: any) => void;

class SyncedDatabase {
    constructor() {
        this.connect();
    }

    register(cb: Callback): number {
        var h = this.handle++;
        this.listeners.set(h, cb);
        return h;
    }

    unregister(handle: number) {
        this.listeners.delete(handle);
    }

    private connect() {
        const hostName = location.hostname.length == 0 ? "localhost" : location.hostname;
        this.socket = new WebSocket("ws://" + hostName + syncPort);
        this.socket.onopen = (event) => this.onOpen();
        this.socket.onerror = (event) => this.onError();
        this.socket.onclose = (event) => this.onClose();
        this.socket.onmessage = (event) => this.onMessage(event.data);
    }

    private onOpen() {
        this.database.forEach((v, k) => {
            var key = k.split("/", 2);
            this.listeners.forEach((l) => l(key[0], key[1], {}));
        });

        this.database.clear();
        this.socket.send(JSON.stringify({ 'sync': {} }));
    }

    private onError() {
        this.reconnect();
    }

    private onClose() {
        this.reconnect();
    }

    private reconnect() {
        this.disconnect();

        if (this.reconnectTimeout == -1) {
            this.reconnectTimeout = setTimeout(() => {
                this.reconnectTimeout = -1;
                this.connect();
            }, 1000);
        }
    }

    private disconnect() {
        this.socket.onopen = null;
        this.socket.onerror = null;
        this.socket.onclose = null;
        this.socket.onmessage = null;
        this.socket.close();
    }

    private onMessage(data: any) {
        var reader = new FileReader()
        reader.onload = () => {
            var j = JSON.parse(reader.result as string);
            j.forEach((c: SyncedItem) => {
                var key = c.table + "/" + c.uuid;
                if (Object.keys(c.state).length == 0)
                    this.database.delete(key);
                else
                    this.database.set(key, c.state);

                this.listeners.forEach((l) => l(c.table, c.uuid, c.state));
            });
        }
        reader.readAsText(data);
    }

    private socket!: WebSocket;
    private database = new Map<String, any>();
    private reconnectTimeout = -1;

    private handle = 0;
    private listeners = new Map<number, Callback>();
}

(window as any).syncDB = new SyncedDatabase();