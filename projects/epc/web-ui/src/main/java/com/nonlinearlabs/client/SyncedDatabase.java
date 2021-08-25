package com.nonlinearlabs.client;

import java.util.TreeMap;

import com.google.gwt.core.client.JavaScriptObject;

public class SyncedDatabase {
    private static TreeMap<Integer, Runnable> autoruns = new TreeMap<Integer, Runnable>();
    private static int maxKey = 0;

    public static void autorun(Runnable runnable) {
        int key = maxKey++;
        autoruns.put(key, runnable);
        autorun(key);
    }

    public native static void autorun(int key) /*-{
        $wnd.Package.tracker.Tracker.autorun(function() {
           @com.nonlinearlabs.client.SyncedDatabase::doAutoRun(I)(key);
       });
    }-*/;

    private static void doAutoRun(int key) {
        if (autoruns.containsKey(key))
            autoruns.get(key).run();
    }

    public static SyncedPresenter getPresetManagerPresenter() {
        return new SyncedPresenter(createReactivePresetmanagerPresenter());
    }

    private native static JavaScriptObject createReactivePresetmanagerPresenter() /*-{
       var v = new $wnd.ReactiveVar();
       $wnd.Package.tracker.Tracker.autorun(function() {
            var newValue = $wnd.presenters.PresetManagerPresenter.create();
            var oldValue = v.get();
            if(JSON.stringify(newValue) != JSON.stringify(oldValue))
                v.set(newValue);
       });
       return v;
    }-*/;

    public static SyncedPresenter getBankPresenter(String uuid) {
        return new SyncedPresenter(createReactiveBankPresenter(uuid));
    }

    private native static JavaScriptObject createReactiveBankPresenter(String uuid) /*-{
       var v = new $wnd.ReactiveVar();
       $wnd.Package.tracker.Tracker.autorun(function() {
            var newValue = $wnd.presenters.BankPresenter.create(uuid);
            var oldValue = v.get();
            if(JSON.stringify(newValue) != JSON.stringify(oldValue))
                v.set(newValue);
       });
       return v;
    }-*/;

    public static SyncedPresenter getPresetPresenter(String uuid) {
        return new SyncedPresenter(createReactivePresetPresenter(uuid));
    }

    private native static JavaScriptObject createReactivePresetPresenter(String uuid) /*-{
       var v = new $wnd.ReactiveVar();
       $wnd.Package.tracker.Tracker.autorun(function() {
            var newValue = $wnd.presenters.PresetPresenter.create(uuid);
            var oldValue = v.get();
            if(JSON.stringify(newValue) != JSON.stringify(oldValue))
                v.set(newValue);
       });
       return v;
    }-*/;
}