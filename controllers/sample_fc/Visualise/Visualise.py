import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("telemetry.csv")
plt.plot(df["time"], df["altitude"], label="Altitude")
plt.plot(df["time"], df["roll"], label="Roll")
plt.plot(df["time"], df["pitch"], label="Pitch")
plt.plot(df["time"], df["yaw"], label="Yaw")
plt.axhline(y=2, label="Target Altitude", linestyle='--')
plt.axhline(y=0, label="Target Roll", linestyle='--')
plt.axhline(y=0, label="Target Pitch", linestyle='--')
plt.axhline(y=0, label="Target Yaw", linestyle='--')
plt.legend()
plt.show()

# plt.plot(df["time"], df["accelX"], label="Accel X")
# plt.plot(df["time"], df["accelY"], label="Accel Y")
# plt.plot(df["time"], df["accelZ"], label="Accel Z")


# plt.plot(df["time"], df["pitchCommand"], label="Pitch Command")
# plt.plot(df["time"], df["rollCommand"], label="Roll Command")
# plt.plot(df["time"], df["yawCommand"], label="Yaw Command")
# plt.legend()
# plt.show()

# plt.plot(df["time"], df["motor_FL"], label="Motor FL")
# plt.plot(df["time"], df["motor_FR"], label="Motor FR")
# plt.plot(df["time"], df["motor_RL"], label="Motor RL")
# plt.plot(df["time"], df["motor_RR"], label="Motor RR")
# plt.legend()
# plt.show()