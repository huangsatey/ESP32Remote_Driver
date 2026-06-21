import matplotlib
matplotlib.use('WebAgg')  # 浏览器后端，无需 Tkinter/PyQt
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import serial
from collections import deque
import threading
import time
import webbrowser

# ============ 配置参数 ============
SERIAL_PORT = 'COM19'      # 修改为你的端口
BAUDRATE = 115200
MAX_POINTS = 100

# 数据队列
data_queue = {
    'time': deque(maxlen=MAX_POINTS),
    'ax': deque(maxlen=MAX_POINTS),
    'ay': deque(maxlen=MAX_POINTS),
    'az': deque(maxlen=MAX_POINTS),
    'gx': deque(maxlen=MAX_POINTS),
    'gy': deque(maxlen=MAX_POINTS),
    'gz': deque(maxlen=MAX_POINTS),
    'temp': deque(maxlen=MAX_POINTS)
}

# ============ 串口读取线程 ============
ser = None
running = True

def serial_reader():
    global ser, running
    try:
        ser = serial.Serial(SERIAL_PORT, BAUDRATE, timeout=1)
        print(f"✅ 已连接到 {SERIAL_PORT}")
    except Exception as e:
        print(f"❌ 串口连接失败: {e}")
        return
    
    while running:
        try:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if line:
                parts = line.split(',')
                if len(parts) == 8:
                    data_queue['time'].append(float(parts[0]) / 1000.0)
                    data_queue['ax'].append(float(parts[1]))
                    data_queue['ay'].append(float(parts[2]))
                    data_queue['az'].append(float(parts[3]))
                    data_queue['temp'].append(float(parts[4]))
                    data_queue['gx'].append(float(parts[5]))
                    data_queue['gy'].append(float(parts[6]))
                    data_queue['gz'].append(float(parts[7]))
        except Exception as e:
            pass
        time.sleep(0.001)

# ============ 实时绘图 ============
fig, axes = plt.subplots(3, 1, figsize=(12, 8))
fig.suptitle('MPU6050 Real-time Monitoring', fontsize=16)

# 子图1: 加速度
ax1 = axes[0]
ax1.set_ylabel('Accel (g)')
ax1.set_title('Acceleration')
ax1.grid(True, alpha=0.3)
line_ax, = ax1.plot([], [], label='X', color='red')
line_ay, = ax1.plot([], [], label='Y', color='green')
line_az, = ax1.plot([], [], label='Z', color='blue')
ax1.legend(loc='upper right')

# 子图2: 陀螺仪
ax2 = axes[1]
ax2.set_ylabel('Gyro (deg/s)')
ax2.set_title('Gyroscope')
ax2.grid(True, alpha=0.3)
line_gx, = ax2.plot([], [], label='X', color='red')
line_gy, = ax2.plot([], [], label='Y', color='green')
line_gz, = ax2.plot([], [], label='Z', color='blue')
ax2.legend(loc='upper right')

# 子图3: 温度
ax3 = axes[2]
ax3.set_xlabel('Time (s)')
ax3.set_ylabel('Temp (C)')
ax3.set_title('Temperature')
ax3.grid(True, alpha=0.3)
line_temp, = ax3.plot([], [], label='Temperature', color='orange')
ax3.legend(loc='upper right')

# ============ 更新函数 ============
def update(frame):
    if len(data_queue['time']) > 1:
        t = list(data_queue['time'])
        if len(t) > 0:
            t_offset = t[0]
            
            line_ax.set_data([x - t_offset for x in t], list(data_queue['ax']))
            line_ay.set_data([x - t_offset for x in t], list(data_queue['ay']))
            line_az.set_data([x - t_offset for x in t], list(data_queue['az']))
            ax1.relim()
            ax1.autoscale_view()
            
            line_gx.set_data([x - t_offset for x in t], list(data_queue['gx']))
            line_gy.set_data([x - t_offset for x in t], list(data_queue['gy']))
            line_gz.set_data([x - t_offset for x in t], list(data_queue['gz']))
            ax2.relim()
            ax2.autoscale_view()
            
            line_temp.set_data([x - t_offset for x in t], list(data_queue['temp']))
            ax3.relim()
            ax3.autoscale_view()
    
    return line_ax, line_ay, line_az, line_gx, line_gy, line_gz, line_temp

# ============ 状态显示 ============
def status_display():
    while running:
        if len(data_queue['time']) > 0:
            last_idx = -1
            print(f"\r📊 {len(data_queue['time'])} pts  "
                  f"AX: {data_queue['ax'][last_idx]:.3f}g  "
                  f"AY: {data_queue['ay'][last_idx]:.3f}g  "
                  f"AZ: {data_queue['az'][last_idx]:.3f}g  "
                  f"T: {data_queue['temp'][last_idx]:.2f}C  ", end='')
        time.sleep(0.5)

# ============ 主程序 ============
if __name__ == "__main__":
    print("=" * 50)
    print("MPU6050 Data Monitor (WebAgg)")
    print("=" * 50)
    print(f"Serial Port: {SERIAL_PORT}")
    print(f"Baudrate: {BAUDRATE}")
    print("浏览器将自动打开 http://127.0.0.1:8988")
    print("按 Ctrl+C 退出")
    print("=" * 50)
    
    # 启动串口读取线程
    serial_thread = threading.Thread(target=serial_reader, daemon=True)
    serial_thread.start()
    
    # 启动状态显示线程
    status_thread = threading.Thread(target=status_display, daemon=True)
    status_thread.start()
    
    # 自动打开浏览器
    webbrowser.open('http://127.0.0.1:8988')
    
    # 启动 WebAgg 服务器
    ani = FuncAnimation(fig, update, interval=50, blit=True)
    
    try:
        plt.tight_layout()
        plt.show()
    except KeyboardInterrupt:
        print("\n正在退出...")
    finally:
        running = False
        if ser and ser.is_open:
            ser.close()
        print("已断开串口连接")