package esiot.radar;

public class MonitoringAgent extends Thread {

	SerialCommChannel channel;
	DashboardView view;
	LogView logger;
	
	static final String APP_PREFIX 	=  "sw:";
	static final String LOG_PREFIX 	=  "lo:";
	
	
	public MonitoringAgent(SerialCommChannel channel, DashboardView view, LogView log) throws Exception {
		this.view = view;
		this.logger = log;
		this.channel = channel;
	}
	
	public void run(){
		while (true){
			try {
				String msg = channel.receiveMsg();
				if (msg.startsWith(APP_PREFIX)){
					handleCommand(msg.substring(APP_PREFIX.length()).trim());
				} else if (msg.startsWith(LOG_PREFIX)){
					this.logger.log(msg.substring(LOG_PREFIX.length()));
				}
			} catch (Exception ex){
				ex.printStackTrace();
			}
		}
	}

	private void handleCommand(String cmd) {
		try {
			if (cmd.equals("clear")) {
				view.clearDetections();
				return;
			}
			int eq = cmd.indexOf('=');
			if (eq < 0) {
				return;
			}
			String key = cmd.substring(0, eq);
			String val = cmd.substring(eq + 1);
			switch (key) {
				case "sectors":
					view.setNumSectors(Integer.parseInt(val));
					break;
				case "sector":
					view.setCurrentSector(Integer.parseInt(val));
					break;
				case "pot":
					view.setPointedSector(Integer.parseInt(val));
					break;
				case "state":
					view.setState(val);
					break;
				case "det":
					String[] p = val.split(",");
					view.setDetection(Integer.parseInt(p[0]), Double.parseDouble(p[1]));
					break;
				default:
					break;
			}
		} catch (Exception ex) {
			logger.log("Invalid message: " + cmd);
		}
	}
}
