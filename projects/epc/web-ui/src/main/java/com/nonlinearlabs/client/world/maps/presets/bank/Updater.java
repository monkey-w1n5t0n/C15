package com.nonlinearlabs.client.world.maps.presets.bank;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;

import com.google.gwt.xml.client.Node;
import com.nonlinearlabs.client.ServerProxy;
import com.nonlinearlabs.client.world.maps.MapsControl;
import com.nonlinearlabs.client.world.maps.NonPosition;
import com.nonlinearlabs.client.world.maps.presets.bank.preset.Preset;

public class Updater {

	private Bank bank;

	public Updater(Bank bank) {
		this.bank = bank;
	}

	private void updateCollapsing(Node bank) {
		String state = ServerProxy.getChildText(bank, "collapsed");
		if (state != "") {
			Boolean stateB = Boolean.parseBoolean(state);
			this.bank.setCollapsed(stateB);
		}
	}

	private void updateAttachment(Node bank) {
		String masterUUID = ServerProxy.getChildText(bank, "attached-to");
		String direction = ServerProxy.getChildText(bank, "attached-direction");

		this.bank.setAttatchedTo(direction);
		this.bank.setMasterUUID(masterUUID);
	}

	private void updateDateOfLastChange(Node bank) {
		String d = ServerProxy.getChildText(bank, "date-of-last-change");
		String state = ServerProxy.getChildText(bank, "state");
		this.bank.setDateOfLastChange(d);
		this.bank.setImportExportState(state);
	}

	private void handleEmptyBank() {
		bank.showEmptyLabel(isBankEmpty());
	}

	private boolean isBankEmpty() {
		return bank.getPresetList().getChildren().isEmpty();
	}

	private void sortByOrderNumber() {
		Collections.sort(this.bank.getPresetList().getChildren(), new Comparator<MapsControl>() {

			@Override
			public int compare(MapsControl a, MapsControl b) {
				Preset pa = (Preset) a;
				Preset pb = (Preset) b;
				return pa.getNumber() - pb.getNumber();
			}
		});
	}

	@SuppressWarnings("unchecked")
	private ArrayList<MapsControl> collectCurrentPresets() {
		return (ArrayList<MapsControl>) this.bank.getPresetList().getChildren().clone();
	}

	private void updateBankName(Node bank) {
		this.bank.header.setBankName(bank.getAttributes().getNamedItem("name").getNodeValue());
	}

	private void updateBankPosition(Node bank) {
		boolean updateServersBankPos = false;

		String x = bank.getAttributes().getNamedItem("x").getNodeValue();
		String y = bank.getAttributes().getNamedItem("y").getNodeValue();

		NonPosition bankPos = this.bank.getNonMaps().getNonLinearWorld().getViewport().getNonPosition()
				.getCenterPoint();

		try {
			bankPos = new NonPosition(Double.parseDouble(x), Double.parseDouble(y));
		} catch (Exception ex) {
			updateServersBankPos = true;
		}

		if (this.bank.getNonPosition().moveTo(bankPos))
			this.bank.requestLayout();

		if (updateServersBankPos)
			this.bank.getNonMaps().getServerProxy().onBankPositionChanged(this.bank);
	}

	private void removeObsoletePresets(ArrayList<MapsControl> currentChildren) {
		boolean needsLayout = false;

		for (MapsControl control : currentChildren) {
			this.bank.getPresetList().removeChild(control);
			needsLayout = true;
		}

		if (needsLayout)
			this.bank.requestLayout();
	}

}
