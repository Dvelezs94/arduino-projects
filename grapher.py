import matplotlib.pyplot as plt
import matplotlib.animation as animation
import pandas as pd
from datetime import datetime
from matplotlib.widgets import TextBox

CSV_FILE = "arduino_log.csv"

fig, ax = plt.subplots()
line, = ax.plot([], [], lw=2)
ax.set_xlabel("Time")
ax.set_ylabel("Value")
n_data_points_to_show = 200
refresh_interval_ms = 5

def calculate_beats_per_min(data_frame , trigger = 550):
    """
    Calculates heartbeat frequency

    data_frame: pandas Dataframe that should contain the field timestamp
    trigger: value to trigger a heartbeat
    
    returns: integer with frequency of data

    timestamp sample:  {timestamp: "2025-08-19T10:36:06.220622", data: "0"}
    """
    first_time = datetime.fromisoformat(data_frame.iloc[0]["timestamp"])
    last_time = datetime.fromisoformat(data_frame.iloc[-1]["timestamp"])

    trigger_counter = len(data_frame[data_frame["value"] > trigger])

    seconds = (last_time - first_time).total_seconds()

    bpm = (trigger_counter / seconds) * 60

    return int(bpm)


def update(frame):
    try:
        df = pd.read_csv(CSV_FILE)
        if df.empty:
            return line,
        df = df.tail(n_data_points_to_show)

        x = pd.to_datetime(df["timestamp"])
        y = df["value"]

        line.set_data(x, y)
        ax.relim()
        ax.autoscale_view()
        bpm = calculate_beats_per_min(df)
        # Place text at top-left of the axes
        ax.text(
            0.01, 0.95, f"BPM: {bpm}",
            transform=ax.transAxes,
            fontsize=10,
            va="top", ha="left",
            bbox={'facecolor':'red', 'alpha':0.3, 'pad':4}
        )
        
        
    except Exception as e:
        print("Error reading file:", e)
    return line,

ani = animation.FuncAnimation(fig, update, interval=refresh_interval_ms, blit=True)
plt.show()
