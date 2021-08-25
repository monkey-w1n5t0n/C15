import { BlazeLayout } from 'meteor/kadira:blaze-layout';
import { FlowRouter } from 'meteor/kadira:flow-router';
import './parameter-editor.ts';
import './preset-manager.ts';
import './web-ui.ts';

FlowRouter.route('/sound', {
    action() {
        BlazeLayout.render('editBuffer', {});
    }
});

FlowRouter.route('/presets', {
    action() {
        BlazeLayout.render('presetManager', {});
    }
});


FlowRouter.route('/NonMaps/war/syncedItems/index.html', {
    action() {
        BlazeLayout.render('webUI', {});
    }
});

