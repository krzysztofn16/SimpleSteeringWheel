import can
import threading
from threading import Timer
import tkinter as tk
from tkinter import ttk
import time
import struct

# [RECEIVED] Timestamp: 1756932305.741736    ID:       292    S Rx    DL:  8    a0 7b a9 42 c1 3f 53 42
# [RECEIVED] Timestamp: 1756932305.743419    ID:       293    S Rx    DL:  8    33 33 93 3f 00 00 00 00

last_engine_status = "OFF"
spray_timer = None
spray_lock = threading.Lock()

radio_timer = None
radio_lock = threading.Lock()

# ---- CAN setup ----
bus = can.interface.Bus(interface='slcan', channel='COM5', bitrate=500000)

# ---- GUI setup ----
root = tk.Tk()
root.title("CAR-SIM")

# Set fixed window size (width x height)
root.geometry("250x500")       # width=600px, height=500px
root.resizable(True, False)   # disable resizing

# Central container to center data
center_frame = ttk.Frame(root)
center_frame.pack(expand=True)

# ---- ACTUAL DATA SECTION ----
actual_data_frame = ttk.LabelFrame(center_frame, text="🔧 Actual Data")
actual_data_frame.pack(padx=10, pady=10, fill='x', expand=True)

# Engine status
engine_status_var = tk.StringVar(value="OFF")
ttk.Label(actual_data_frame, text="Engine:").grid(row=0, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=engine_status_var).grid(row=0, column=1, sticky='we')

def gradual_stop():
    current_speed = speed_value.get()
    while current_speed > 0:
        current_speed = max(0, current_speed - 5)  # Decrease by 5 per step
        speed_value.set(current_speed)
        speed_slider.set(current_speed)
        speed_display.config(text=f"Selected Speed: {current_speed}")
        time.sleep(0.3)

def monitor_engine_status():
    global last_engine_status
    while True:
        current_status = engine_status_var.get()
        if last_engine_status == "ON" and current_status == "OFF":
            gradual_stop()
        last_engine_status = current_status
        time.sleep(0.5)

# Temperature
temperature_var = tk.DoubleVar(value=20.0)
ttk.Label(actual_data_frame, text="Temperature:").grid(row=1, column=0, sticky='w')
temperature_label = ttk.Label(actual_data_frame, text=f"{temperature_var.get():.2f}°C")
temperature_label.grid(row=1, column=1, sticky='we')

def update_temperature_label():
    temperature_label.config(text=f"{temperature_var.get():.2f}°C")
    root.after(500, update_temperature_label)

update_temperature_label()

def simulate_temperature_rise():
    start_temp = 20.0
    target_temp = 90.0
    duration = 60  # seconds
    interval = 1   # update every 1 second
    steps = duration // interval
    temp_step = (target_temp - start_temp) / steps

    current_temp = start_temp

    while True:
        if engine_status_var.get() == "ON" and current_temp < target_temp:
            current_temp += temp_step
            rounded_temp = round(current_temp,2)
            temperature_var.set(rounded_temp)
        elif engine_status_var.get() == "OFF" and current_temp > start_temp:
            current_temp -= temp_step/2
            rounded_temp = round(current_temp,2)
            temperature_var.set(rounded_temp)
        time.sleep(interval)

# Car mode
car_mode_var = tk.StringVar(value="COMFORT")
ttk.Label(actual_data_frame, text="Drive Mode:").grid(row=2, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=car_mode_var).grid(row=2, column=1, sticky='we')

# ESC
esc_var = tk.StringVar(value="ON")
ttk.Label(actual_data_frame, text="ESC:").grid(row=3, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=esc_var).grid(row=3, column=1, sticky='we')

# Radio status
radio_status_var = tk.StringVar(value="OFF")
ttk.Label(actual_data_frame, text="Radio:").grid(row=4, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=radio_status_var).grid(row=4, column=1, sticky='we')

def set_radio():
    global radio_timer

    def turn_off_radio():
        with radio_lock:
            radio_status_var.set("OFF")

    with radio_lock:
        # Set spray ON immediately
        radio_status_var.set("ON")

        # Cancel previous timer if exists
        if radio_timer is not None:
            radio_timer.cancel()

        # Start a new timer: 3 seconds (2s spray + 1s wait for next signal)
        radio_timer = Timer(3.0, turn_off_radio)
        radio_timer.start()

# Wipers
wiper_status_var = tk.StringVar(value="OFF")
ttk.Label(actual_data_frame, text="Wipers:").grid(row=5, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=wiper_status_var).grid(row=5, column=1, sticky='we')

# Wiper fluid spray
spray_status_var = tk.StringVar(value="OFF")
ttk.Label(actual_data_frame, text="Spray:").grid(row=6, column=0, sticky='w')
ttk.Label(actual_data_frame, textvariable=spray_status_var).grid(row=6, column=1, sticky='we')

def set_spray_for_3sec():
    global spray_timer

    def turn_off_spray():
        with spray_lock:
            spray_status_var.set("OFF")

    with spray_lock:
        # Set spray ON immediately
        spray_status_var.set("ON")

        # Cancel previous timer if exists
        if spray_timer is not None:
            spray_timer.cancel()

        # Start a new timer: 3 seconds (2s spray + 1s wait for next signal)
        spray_timer = Timer(3.0, turn_off_spray)
        spray_timer.start()

actual_data_frame.columnconfigure(1, weight=1)

# ---- DRIVING PARAMETERS SECTION ----
driving_frame = ttk.LabelFrame(center_frame, text="🚗 Driving Parameters")
driving_frame.pack(padx=10, pady=10, fill='x', expand=True)

# Turn ratio
turn_ratio_var = tk.StringVar(value="0.00")
ttk.Label(driving_frame, text="Turn Ratio:").grid(row=0, column=0, sticky='w')
ttk.Label(driving_frame, textvariable=turn_ratio_var).grid(row=0, column=1, sticky='w')

# Steering angle - left and right
steering_angle_left_var = tk.StringVar(value="0°")
steering_angle_right_var = tk.StringVar(value="0°")

ttk.Label(driving_frame, text="Steering Angle (L/R):").grid(row=1, column=0, sticky='w')
angle_frame = ttk.Frame(driving_frame)
angle_frame.grid(row=1, column=1, sticky='we')

ttk.Label(angle_frame, textvariable=steering_angle_left_var, width=6).pack(side='left', padx=(0, 5))
ttk.Label(angle_frame, text="/").pack(side='left')
ttk.Label(angle_frame, textvariable=steering_angle_right_var, width=6).pack(side='left', padx=(5, 0))

actual_data_frame.columnconfigure(1, weight=1)

# ---- Speed Slider ----
speed_value = tk.IntVar(value=0)

def update_speed_label(val):
    if engine_status_var.get() == "OFF":
        speed_display.config(text="Engine OFF - Speed: 0")
    else:
        speed_display.config(text=f"Selected Speed: {int(float(val))}")

ttk.Label(root, text="Set Speed (0-250):").pack()
speed_slider = ttk.Scale(root, from_=0, to=250, orient='horizontal', variable=speed_value, command=update_speed_label)
speed_slider.pack(fill='x', padx=10)

speed_display = ttk.Label(root, text="Selected Speed: 0")
speed_display.pack(pady=5)


# ---- RPM Slider ----
RPM_value = tk.IntVar(value=0)

def update_RPM_label(val):
    RPM_display.config(text=f"Selected RPM: {int(float(val))}")

ttk.Label(root, text="Set RPM (0-6500):").pack()
RPM_slider = ttk.Scale(root, from_=0, to=6500, orient='horizontal', variable=RPM_value, command=update_RPM_label)
RPM_slider.pack(fill='x', padx=10)

RPM_display = ttk.Label(root, text="Selected RPM: 0")
RPM_display.pack(pady=5)

# ---- Gear Selection (Radio Buttons) ----
gear_var = tk.StringVar(value="P")  # default to gear 1

ttk.Label(root, text="Select Gear:").pack(pady=5)

gear_frame = ttk.Frame(root)
gear_frame.pack(pady=5)

gears = [("R", 0x00), ("P", 0x01), ("D", 0x02)]
gear_map = {label: value for label, value in gears}

for label, _ in gears:
    ttk.Radiobutton(gear_frame, text=label, variable=gear_var, value=label).pack(side='left', padx=10)

# ---- CAN Sender Thread ----
def send_periodically():
    while True:
        if engine_status_var.get() == "ON":
            speed = int(speed_slider.get())
            speed = min(max(speed, 0), 250)
        else:
            speed = 0

        if engine_status_var.get() == "ON":
            RPM = int(RPM_slider.get())
            RPM = min(max(RPM, 0), 6500)
        else:
            RPM = 0

        # Convert RPM to 2 bytes
        rpm_low = RPM & 0xFF
        rpm_high = (RPM >> 8) & 0xFF

        gear_label = gear_var.get()
        gear_value = gear_map.get(gear_label, 0x01)

        oil_temp = int(temperature_var.get()) #int value is enough for steer ECU

        data = [speed, rpm_low, rpm_high, gear_value, oil_temp] + [0] * 3

        msg = can.Message(arbitration_id=0x400, data=data, is_extended_id=False)

        try:
            bus.send(msg)
            timestamp = time.time()
            formatted_data = " ".join(f"{byte:02x}" for byte in msg.data)
            print(f"[SENT]     Timestamp: {timestamp:.6f}    ID: {msg.arbitration_id:X}    S Tx    DL: {msg.dlc:2d}    {formatted_data}")
        except can.CanError:
            print("⚠️ Message NOT sent")

        time.sleep(1)

# ---- CAN Receiver Thread ----
def receive_messages():
    for msg in bus:
        timestamp = msg.timestamp
        formatted_data = " ".join(f"{byte:02x}" for byte in msg.data)
        print(f"[RECEIVED] Timestamp: {timestamp:.6f}    ID: {msg.arbitration_id:X}    S Rx    DL: {msg.dlc:2d}    {formatted_data}")

        if msg.arbitration_id == 0x123 and msg.data[0] == 0x92:
            if msg.data[1] == 0xC4:
                engine_status_var.set("ON")
            elif msg.data[1] == 0xC5:
                engine_status_var.set("OFF")
        
        if msg.arbitration_id == 0x123 and msg.data[0] == 0x9b:
            if msg.data[1] == 0xe9:
                car_mode_var.set("COMFORT")
                # esc_var.set("OFF")
            elif msg.data[1] == 0xea:
                car_mode_var.set("ECO")
                # esc_var.set("OFF")
            elif msg.data[1] == 0xeb:
                car_mode_var.set("SPORT")

        if msg.arbitration_id == 0x123 and msg.data[0] == 0x9c:
            if msg.data[1] == 0xfd and esc_var.get() == "ON":
                esc_var.set("OFF")
            elif msg.data[1] == 0xfd and esc_var.get() == "OFF":
                esc_var.set("ON")
        
        if msg.arbitration_id == 0x123 and msg.data[0] == 0x42:
            if msg.data[1] == 0x01:
                wiper_status_var.set("ON")
            elif msg.data[1] == 0x00:
                wiper_status_var.set("OFF")
            elif msg.data[1] == 0xc6:
                set_spray_for_3sec()
        if msg.arbitration_id == 0x123 and msg.data[0:2] == b'\x9A\xD7':
            set_radio()
        
        if msg.arbitration_id == 0x125 and msg.dlc>=4:
            raw_bytes = bytes(msg.data[0:4])
            turn_ratio = struct.unpack('<f',raw_bytes)[0] #little endian float
            turn_ratio_var.set(f"{turn_ratio:.2f}")
        
        if msg.arbitration_id == 0x124:
            raw_bytes_left_wheel = bytes(msg.data[0:4])
            raw_bytes_right_wheel = bytes(msg.data[4:8])
            left_wheel = struct.unpack('<f',raw_bytes_left_wheel)[0]
            right_wheel = struct.unpack('<f',raw_bytes_right_wheel)[0]
            steering_angle_left_var.set(f"{left_wheel:.2f}")
            steering_angle_right_var.set(f"{right_wheel:.2f}")


# ---- Start Threads ----
send_thread = threading.Thread(target=send_periodically, daemon=True)
send_thread.start()

receive_thread = threading.Thread(target=receive_messages, daemon=True)
receive_thread.start()

# ---- Start GUI ----
temperature_thread = threading.Thread(target=simulate_temperature_rise, daemon=True)
temperature_thread.start()

engine_monitor_thread = threading.Thread(target=monitor_engine_status, daemon=True)
engine_monitor_thread.start()

root.mainloop()
