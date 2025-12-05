
import tkinter as tk
from tkinter import ttk
import datetime
import hid
from dataclasses import dataclass
import sys

global intervalTime 
intervalTime = 1

# Servo Gap
global servoGap
servoGap = 10

# # Speed Gap
global SpdGap
SpdGap = 2

# Dataclass định nghĩa thông tin thiết bị USB (từ USB_interface.py)
@dataclass
class device_info:
    VID: int = 1234  # Vendor ID
    PID: int = 2345  # Product ID
    Manufacturer: str = "BQK"  # Manufacturer string
    Product: str = "STM32 USB TEST"  # Product string
    Serial_number: str = "512203"  # Serial number

# Hàm liệt kê và tìm thiết bị HID (từ USB_interface.py)
def list_hid_devices(dec_info):
    for device in hid.enumerate():
        if device['vendor_id'] == dec_info.VID and device['product_id'] == dec_info.PID:
            if device['manufacturer_string'] != dec_info.Manufacturer:
                return 1, None  # Sai Manufacturer
            elif device['product_string'] != dec_info.Product:
                return 2, None  # Sai Product
            else:
                return 0, device['path']  # Tìm thấy thiết bị
    return 4, None  # Không tìm thấy thiết bị

# Hàm mở thiết bị USB (từ USB_interface.py)
def open_device():
    device = hid.device()
    dec_info = device_info()
    index, path = list_hid_devices(dec_info)
    if index == 0:
        device.open_path(path)
        print("Open Device Sucess!\n")
        return device
    else:
        print("Open Device Failed!\n")
        return None

# Hàm gửi dữ liệu qua USB HID (từ USB_interface.py)
def send_data(device, data):
    device = open_device()
    if device is not None:
        # Viết data xuống USB
        # print(f"0{data}".encode("UTF-8"))
        device.write(data)
        
        # Nhận data từ USB
        tmp = device.read(64)
        print("feedback data: ")
        print("".join(map(chr, tmp)))
        
        # current_time = datetime.datetime.now()
        # timestamp = current_time.strftime("%H:%M:%S")
        # print(f"[{timestamp}] Gửi: 0{data}".encode("UTF-8"))
    else:
        print("NO USB!")

class RobotControlApp:
    def __init__(self, master):
        self.master = master
        master.title("MERC ROBOT CONTROL")

        # Tăng kích thước font lên 2.5 lần
        self.font_size = 20  # Font mặc định khoảng 10, tăng lên 25 (2.5x)
        self.custom_font = ("Arial", self.font_size)

        # Khởi tạo các biến điều khiển
        self.servo_angle = tk.IntVar(value=0)
        self.step_motor_direction = tk.StringVar(value="Dừng")
        self.wheel_speed = tk.IntVar(value=84)
        self.robot_mode = tk.StringVar(value="Điều khiển")

        # Kết nối USB
        self.device = open_device()

        # --- Giao diện Servo Motor ---
        servo_frame = ttk.LabelFrame(master, text="Servo Motor (JKL)")
        servo_frame.grid(row=0, column=0, padx=10, pady=10, sticky="ew")
        servo_frame.config(style="Custom.TLabelframe")

        ttk.Label(servo_frame, text="Góc Servo:", font=self.custom_font).pack(side=tk.LEFT, padx=5)
        self.servo_entry = ttk.Entry(servo_frame, textvariable=self.servo_angle, width=5, font=self.custom_font)
        self.servo_entry.pack(side=tk.LEFT, padx=5)
        ttk.Label(servo_frame, text="° (0-180)", font=self.custom_font).pack(side=tk.LEFT, padx=5)
        # ttk.Button(servo_frame, text="Set 0", command=lambda: self.set_value(self.servo_angle, 0), style="Custom.TButton").pack(side=tk.RIGHT, padx=5)

        # --- Giao diện Step Motor ---
        step_frame = ttk.LabelFrame(master, text="Step Motor (Up/Down Arrow)")
        step_frame.grid(row=1, column=0, padx=10, pady=10, sticky="ew")
        step_frame.config(style="Custom.TLabelframe")

        self.step_direction_label = ttk.Label(step_frame, text="Độ cao: Dừng", font=self.custom_font)
        self.step_direction_label.pack(padx=5, pady=2)

        # --- Giao diện Tốc độ bánh xe ---
        wheel_frame = ttk.LabelFrame(master, text="Speed 4 Wheel (WS)")
        wheel_frame.grid(row=2, column=0, padx=10, pady=10, sticky="ew")
        wheel_frame.config(style="Custom.TLabelframe")

        ttk.Label(wheel_frame, text="Tốc độ:", font=self.custom_font).pack(side=tk.LEFT, padx=5)
        self.wheel_entry = ttk.Entry(wheel_frame, textvariable=self.wheel_speed, width=5, font=self.custom_font)
        self.wheel_entry.pack(side=tk.LEFT, padx=5)
        ttk.Label(wheel_frame, text="% (0-100)", font=self.custom_font).pack(side=tk.LEFT, padx=5)

        # Thêm 5 nút tốc độ
        # ttk.Button(wheel_frame, text="1: 50%", command=lambda: self.set_value(self.wheel_speed, 50), style="Custom.TButton").pack(side=tk.LEFT, padx=5)
        # ttk.Button(wheel_frame, text="2: 80%", command=lambda: self.set_value(self.wheel_speed, 80), style="Custom.TButton").pack(side=tk.LEFT, padx=5)
        # ttk.Button(wheel_frame, text="3: 100%", command=lambda: self.set_value(self.wheel_speed, 100), style="Custom.TButton").pack(side=tk.LEFT, padx=5)
        # ttk.Button(wheel_frame, text=f"4: {speedA}%", command=lambda: self.set_value(self.wheel_speed, speedA), style="Custom.TButton").pack(side=tk.LEFT, padx=5)
        # ttk.Button(wheel_frame, text=f"5: {speedB}%", command=lambda: self.set_value(self.wheel_speed, speedB), style="Custom.TButton").pack(side=tk.LEFT, padx=5)

        # --- Giao diện Mode ---
        mode_frame = ttk.LabelFrame(master, text="Mode Robot")
        mode_frame.grid(row=3, column=0, padx=10, pady=10, sticky="ew")
        mode_frame.config(style="Custom.TLabelframe")

        self.mode_label = ttk.Label(mode_frame, text="Mode: Điều khiển", font=self.custom_font)
        self.mode_label.pack(padx=5, pady=5)
        ttk.Button(mode_frame, text="Chuyển Mode", command=self.toggle_mode, style="Custom.TButton").pack(padx=5, pady=5)

        # Tùy chỉnh style để tăng kích thước
        style = ttk.Style()
        style.configure("Custom.TLabelframe.Label", font=self.custom_font)
        style.configure("Custom.TButton", font=self.custom_font)

        # Binding phím điều khiển
        master.bind('<Right>', self.servo_increase)  # Tăng góc servo
        master.bind('<Left>', self.servo_decrease)  # Giảm góc servo
        master.bind('<Up>', self.step_direction_up_press)  # Quay lên
        master.bind('<KeyRelease-Up>', self.step_direction_release)  # Dừng khi nhả phím Up
        master.bind('<Down>', self.step_direction_down_press)  # Quay xuống
        master.bind('<KeyRelease-Down>', self.step_direction_release)  # Dừng khi nhả phím Down
        master.bind('w', self.increase_wheel_speed)  # Tăng tốc độ PWM
        master.bind('s', self.decrease_wheel_speed)  # Giảm tốc độ PWM
        # master.bind('1', lambda event: self.set_value(self.wheel_speed, 50))  # 50%
        # master.bind('2', lambda event: self.set_value(self.wheel_speed, 80))  # 80%
        # master.bind('3', lambda event: self.set_value(self.wheel_speed, 100))  # 100%
        # master.bind('4', lambda event: self.set_value(self.wheel_speed, speedA))  # speedA
        # master.bind('5', lambda event: self.set_value(self.wheel_speed, speedB))  # speedB
        master.bind('j', lambda event: self.set_value(self.servo_angle, 0))  # Servo 0 độ
        master.bind('k', lambda event: self.set_value(self.servo_angle, 90))  # Servo 90 độ
        master.bind('l', lambda event: self.set_value(self.servo_angle, 180))  # Servo 180 độ

        # Binding Enter để xác nhận giá trị từ Entry
        self.servo_entry.bind('<Return>', self.validate_servo_entry)
        self.wheel_entry.bind('<Return>', self.validate_wheel_entry)

        # Biến kiểm soát nhấn giữ step motor
        self.step_direction_pressed = False

        # Bắt đầu gửi dữ liệu liên tục
        # self.send_data_periodically2()
        self.send_data_periodically3()

    # --- Hàm hỗ trợ ---
    def set_value(self, variable, value):
        variable.set(value)
        self.update_labels()

    def validate_servo_entry(self, event):
        try:
            value = int(self.servo_entry.get())
            if 0 <= value <= 180:
                self.servo_angle.set(value)
            else:
                self.servo_angle.set(90)
        except ValueError:
            self.servo_angle.set(90)
        self.update_labels()

    def validate_wheel_entry(self, event):
        try:
            value = int(self.wheel_entry.get())
            if 0 <= value <= 100:
                self.wheel_speed.set(value)
            else:
                self.wheel_speed.set(50)
        except ValueError:
            self.wheel_speed.set(50)
        self.update_labels()

    def update_labels(self):
        self.step_direction_label.config(text=f"Độ cao: {self.step_motor_direction.get()}")
        self.mode_label.config(text=f"Mode: {self.robot_mode.get()}")

    # --- Hàm điều khiển Servo ---
    def servo_increase(self, event):
        if self.servo_angle.get() < 180:
            self.servo_angle.set(self.servo_angle.get() + servoGap)

    def servo_decrease(self, event):
        if self.servo_angle.get() > 0:
            self.servo_angle.set(self.servo_angle.get() - servoGap)

    # --- Hàm điều khiển Step Motor ---
    def step_direction_up_press(self, event):
        self.step_motor_direction.set("Lên")
        self.step_direction_pressed = True
        self.update_labels()

    def step_direction_down_press(self, event):
        self.step_motor_direction.set("Xuống")
        self.step_direction_pressed = True
        self.update_labels()

    def step_direction_release(self, event):
        self.step_direction_pressed = False
        self.step_motor_direction.set("Dừng")
        self.update_labels()

    # --- Hàm điều khiển Tốc độ bánh xe ---
    def increase_wheel_speed(self, event=None):
        if self.wheel_speed.get() < 100:
            self.wheel_speed.set(self.wheel_speed.get() + SpdGap)

    def decrease_wheel_speed(self, event=None):                                                                                                                                                                                                              
        if self.wheel_speed.get() > 70:
            self.wheel_speed.set(self.wheel_speed.get() - SpdGap)

    # --- Hàm chuyển đổi Mode ---
    def toggle_mode(self):
        self.robot_mode.set("Tự động" if self.robot_mode.get() == "Điều khiển" else "Điều khiển")
        self.update_labels()

    # --- Hàm gửi dữ liệu qua USB ---
    def send_data_periodically2(self):
        mode_val = '1' if self.robot_mode.get() == "Điều khiển" else '2'
        dir_step = 'u' if self.step_motor_direction.get() == "Lên" else 'd' if self.step_motor_direction.get() == "Xuống" else 's'
        pwm_dc = chr(self.wheel_speed.get())
        
        servo_angle  = chr(self.servo_angle.get())
        # servo_angle1 = servo_angle if servo_angle < chr(100) else chr(100)
        # servo_angle2 = servo_angle - 100 if servo_angle > chr(100) else chr(0) 
        # data = str(mode_val) + str(dir_step) + str(pwm_dc) + str(servo_angle1) + str(servo_angle2)
        data = str(mode_val) + str(dir_step) + str(pwm_dc) + str(servo_angle)
        
        send_data(self.device, data)
        
        self.master.after(intervalTime, self.send_data_periodically2)
        
    def send_data_periodically3(self):
        if self.device is None:  # Retry connection if no device is available
            print("Retrying device connection...")
            self.device = open_device()
            if self.device is None:
                self.master.after(intervalTime, self.send_data_periodically3)
                return
        
        mode_val = ord('1') if self.robot_mode.get() == "Điều khiển" else ord('2')
        dir_step = ord('u') if self.step_motor_direction.get() == "Lên" else ord('d') if self.step_motor_direction.get() == "Xuống" else ord('s')
        pwm_dc = self.wheel_speed.get() # Đảm bảo 0-100
        servo_angle = self.servo_angle.get() # Đảm bảo 0-180
        # servo_angle1 = servo_angle if servo_angle < 100 else 100
        # servo_angle2 = servo_angle - 100 if servo_angle > 100 else 0 
        # data = str(mode_val) + str(dir_step) + str(pwm_dc) + str(servo_angle1) + str(servo_angle2)
        data = bytes([0, mode_val, dir_step, pwm_dc, servo_angle])
        
        print("Size:", len(data))
        print("Data:", data)
        send_data(self.device, data)
        
        try:
            self.device.write(data)
            print("From Period3, Sent: ", data)
        except AttributeError:
            print("Error: Device is not available.")

        self.master.after(intervalTime, self.send_data_periodically3)

if __name__ == "__main__":
    root = tk.Tk()
    app = RobotControlApp(root)
    root.mainloop()