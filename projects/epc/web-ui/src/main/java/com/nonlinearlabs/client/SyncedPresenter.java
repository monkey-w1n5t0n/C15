package com.nonlinearlabs.client;

import com.google.gwt.core.client.JavaScriptObject;
import com.google.gwt.core.client.JsArrayString;

public class SyncedPresenter {
    public SyncedPresenter(JavaScriptObject obj) {
        this.obj = obj;
    }

    public native String getString(String key) /*-{
        return this.@com.nonlinearlabs.client.SyncedPresenter::obj.get()[key] || "";
    }-*/;

    public native JsArrayString getStringArray(String key) /*-{
        return this.@com.nonlinearlabs.client.SyncedPresenter::obj.get()[key] || [];
    }-*/;

    public native int getNumber(String key) /*-{
        return this.@com.nonlinearlabs.client.SyncedPresenter::obj.get()[key] || 0;
    }-*/;

    public native boolean getBool(String key) /*-{
        return this.@com.nonlinearlabs.client.SyncedPresenter::obj.get()[key] || false;
    }-*/;

    private JavaScriptObject obj;
}