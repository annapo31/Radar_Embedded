package esiot.radar;

import java.awt.*;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

import javax.swing.*;

class DashboardView extends JFrame {

	private static int NUM_SECTORS = 6;

	private final JLabel stateLabel = new JLabel("IDLE", SwingConstants.CENTER);
	private final JPanel sectorsPanel = new JPanel();

	private JLabel[] sectorLabels;
	private Double[] distances;
	private int currentSector = 0;

	private DashboardController controller;

	public DashboardView() {
		super(".:: Radar System ::.");
		setSize(400, 450);

		stateLabel.setOpaque(true);
		stateLabel.setForeground(Color.WHITE);
		stateLabel.setFont(stateLabel.getFont().deriveFont(Font.BOLD, 22f));
		stateLabel.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));
		applyStateColor("IDLE");

		sectorsPanel.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));
		buildSectors(NUM_SECTORS);

		getContentPane().setLayout(new BorderLayout());
		getContentPane().add(stateLabel, BorderLayout.NORTH);
		getContentPane().add(sectorsPanel, BorderLayout.CENTER);

		addWindowListener(new WindowAdapter() {
			public void windowClosing(WindowEvent ev) {
				System.exit(-1);
			}
		});
	}

	public void display() {
		SwingUtilities.invokeLater(() -> this.setVisible(true));
	}

	public void registerController(DashboardController contr) {
		this.controller = contr;
	}

	public void setNumSectors(int n) {
		SwingUtilities.invokeLater(() -> {
			buildSectors(Math.max(1, n));
			sectorsPanel.revalidate();
			refresh();
		});
	}

	public void setCurrentSector(int sector) {
		SwingUtilities.invokeLater(() -> {
			currentSector = sector;
			if (sector >= 1 && sector <= distances.length) {
				distances[sector - 1] = null; 
			}
			refresh();
		});
	}

	public void setPointedSector(int sector) {
		SwingUtilities.invokeLater(() -> {
			currentSector = sector;
			if (sector >= 1 && sector <= distances.length) {
				distances[sector - 1] = null; // Pulisce il rilevamento precedente per il nuovo settore manuale
			}
			refresh();
		});
	}

	public void setDetection(int sector, double distance) {
		SwingUtilities.invokeLater(() -> {
			if (sector >= 1 && sector <= distances.length) {
				distances[sector - 1] = distance;
			}
			refresh();
		});
	}

	public void clearDetections() {
		SwingUtilities.invokeLater(() -> {
			java.util.Arrays.fill(distances, null);
			refresh();
		});
	}

	public void setState(String state) {
		SwingUtilities.invokeLater(() -> {
			stateLabel.setText(state);
			applyStateColor(state);
			if (state.equals("IDLE")) {
				currentSector = 0;
				java.util.Arrays.fill(distances, null);
			}
			refresh();
		});
	}

	private void buildSectors(int n) {
		sectorsPanel.removeAll();
		sectorsPanel.setLayout(new GridLayout(n, 1, 5, 5));
		sectorLabels = new JLabel[n];
		distances = new Double[n];
		for (int i = 0; i < n; i++) {
			JLabel l = new JLabel();
			l.setOpaque(true);
			l.setBorder(BorderFactory.createLineBorder(Color.DARK_GRAY));
			l.setHorizontalAlignment(SwingConstants.CENTER);
			sectorLabels[i] = l;
			sectorsPanel.add(l);
		}
		refresh();
	}

	private void refresh() {
		for (int i = 0; i < sectorLabels.length; i++) {
			JLabel l = sectorLabels[i];
			l.setBorder((i + 1 == currentSector)
					? BorderFactory.createLineBorder(Color.BLUE, 4)
					: BorderFactory.createLineBorder(Color.DARK_GRAY));
			if (distances[i] != null) {
				l.setText("Sector " + (i + 1) + ":  OBJECT at "
						+ String.format("%.1f", distances[i] * 100) + " cm");
				l.setBackground(new Color(255, 170, 170));
			} else {
				l.setText("Sector " + (i + 1) + ":  no object");
				l.setBackground((i + 1 == currentSector) ? new Color(170, 215, 255) : Color.WHITE);
			}
		}
		sectorsPanel.repaint();
	}

	private void applyStateColor(String state) {
		Color c;
		switch (state) {
			case "WORKING":
				c = new Color(46, 139, 87);
				break;
			case "PRE_ALARM":
				c = new Color(230, 140, 0);
				break;
			case "ALARM":
				c = new Color(200, 30, 30);
				break;
			default:
				c = Color.GRAY;
				break;
		}
		stateLabel.setBackground(c);
	}
}
