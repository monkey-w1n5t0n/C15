declare var global;

class PresetManagerPresenter {
    banks = new Array<string>();
    directLoad = false;
    loadedPresetNumber = "";

    static create(): PresetManagerPresenter {
        try {
            var presenter = new PresetManagerPresenter();
            const pm = global.sync.queryItem("/preset-manager");
            const dl = global.sync.queryItem("/settings/DirectLoad");
            presenter.banks = Array.from(pm.banks); // trigger exception if undefined
            presenter.directLoad = dl.value == "on";
            presenter.loadedPresetNumber = "TODO";
            return presenter;
        }
        catch (err) {
            return new PresetManagerPresenter();
        }
    }
}

class BankPresenter {
    constructor(uuid: string) {
        this.uuid = uuid;
    }

    uuid = "";
    name = "";
    orderNumber = 0;
    presets = new Array<string>();
    selected = false;
    x = 0.0;
    y = 0.0;
    comment = "";
    dateOfImportFile = "";
    dateOfExportFile = "";
    nameOfExportFile = "";
    nameOfImportFile = "";

    static create(uuid: string): BankPresenter {
        try {
            var presenter = new BankPresenter(uuid);
            const pm = global.sync.queryItem("/preset-manager");
            const bank = global.sync.queryItem("/bank/" + uuid);
            presenter.name = bank.name;
            presenter.orderNumber = pm.banks.findIndex((e: string) => e == uuid) + 1;
            presenter.presets = Array.from(bank.presets); // trigger exception if undefined
            presenter.selected = pm['selected-bank'] == uuid;
            presenter.x = parseFloat(bank.x) || 0;
            presenter.y = parseFloat(bank.y) || 0;

            presenter.comment = bank.attributes.Comment || "";
            presenter.dateOfImportFile = bank.attributes['Date of Import File'] || "";
            presenter.nameOfImportFile = bank.attributes['Name of Import File'] || "";
            presenter.dateOfExportFile = bank.attributes['Date of Export File'] || "";
            presenter.nameOfExportFile = bank.attributes['Date of Export File'] || "";

            return presenter;
        }
        catch (err) {
            return new BankPresenter(uuid);
        }
    }
}


class PresetPresenter {
    constructor(uuid: string) {
        this.uuid = uuid;
    }

    uuid = "";
    name = "";
    orderNumber = 0;
    selected = false;
    loaded = false;
    comment = "";
    color = "";
    deviceName = "";
    softwareVersion = "";
    storeTime = "";

    static create(uuid: string): PresetPresenter {
        try {
            var presenter = new PresetPresenter(uuid);

            const preset = global.sync.queryItem("/preset/" + uuid);
            const bank = global.sync.queryItem("/bank/" + preset["bank-uuid"]);
            const editbuffer = global.sync.queryItem("/editbuffer");

            presenter.name = preset.name;
            presenter.orderNumber = bank.presets.findIndex((e: string) => e == uuid) + 1;
            presenter.selected = bank['selected-preset'] == uuid;
            presenter.loaded = editbuffer['loaded-preset'] == uuid;
            presenter.comment = preset.attributes.Comment || "";
            presenter.color = preset.attributes.color || "";
            presenter.deviceName = preset.attributes.DeviceName || "";
            presenter.softwareVersion = preset.attributes.SoftwareVersion || "";
            presenter.storeTime = preset.attributes.StoreTime || "";

            return presenter;
        }
        catch (err) {
            return new PresetPresenter(uuid);
        }
    }
}

class EditBufferPresenter {
    groups = new Array<string>();

    static create(): EditBufferPresenter {
        try {
            var presenter = new EditBufferPresenter();
            var eb = global.sync.queryItem("/editbuffer");
            presenter.groups = Array.from(eb.parametergroups.flat());
            return presenter;
        }
        catch (err) {
            return new EditBufferPresenter();
        }
    }
}

class ParameterGroupPresenter {
    parameters = new Array<string>();
    id = "";
    name = "";

    static create(id: string): ParameterGroupPresenter {
        try {
            var presenter = new ParameterGroupPresenter();
            var group = global.sync.queryItem("/parametergroup/" + id);
            presenter.id = id;
            presenter.name = group.name;
            presenter.parameters = Array.from(group.parameters);
            return presenter;
        } catch (err) {
            return new ParameterGroupPresenter();
        }
    }
}


class ParameterPresenter {
    id = "";
    name = "";
    value = "";

    static create(id: string): ParameterPresenter {
        try {
            var presenter = new ParameterPresenter();
            var param = global.sync.queryItem("/parameter/" + id);
            presenter.id = id;
            presenter.name = param.name;
            presenter.value = param.value;
            return presenter;
        } catch (err) {
            return new ParameterPresenter();
        }
    }
}

export { PresetManagerPresenter };
export { BankPresenter };
export { PresetPresenter };
export { EditBufferPresenter };
export { ParameterGroupPresenter };
export { ParameterPresenter };

(window as any).presenters = {
    PresetManagerPresenter,
    BankPresenter,
    PresetPresenter,
    EditBufferPresenter,
    ParameterGroupPresenter,
    ParameterPresenter
}