import { Tracker } from 'meteor/tracker';
import './preset-manager.html';
import { EditBufferPresenter, ParameterGroupPresenter, ParameterPresenter } from './presenters';

declare var Template;

Template.editBuffer.onCreated(function () {
    const instance = this;
    instance.presenter = new ReactiveVar<EditBufferPresenter>(EditBufferPresenter.create());

    Tracker.autorun(() => {
        instance.presenter.set(EditBufferPresenter.create());
    });
});

Template.editBuffer.helpers({
    getParameterGroups() {
        return Template.instance().presenter.get().groups.map(p => ParameterGroupPresenter.create(p));
    }
});

Template.parameterGroup.helpers({
    getParameters() {
        return this.parameters.map(p => ParameterPresenter.create(p));
    }
});