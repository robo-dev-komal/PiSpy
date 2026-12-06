# PiSpy – Raspberry Pi Surveillance & Live Streaming System

<p align="center">
  <strong>A Raspberry Pi-powered surveillance project for live webcam streaming, motion detection and remote monitoring.</strong>
</p>

---

## 1. Introduction

**PiSpy** is a lightweight surveillance project built using a Raspberry Pi and a USB webcam. It allows users to capture live video, access the camera feed through a web browser and experiment with motion detection and remote monitoring.

The project explores two different approaches:

1. **OpenCV + C++:** A custom-built application that captures webcam frames and streams them over HTTP using MJPEG.
2. **Motion + motionEye:** A ready-to-use surveillance solution that provides motion detection and a web-based camera management interface.

Both approaches can be explored independently.

### Project Objectives

- Build an affordable surveillance system using Raspberry Pi.
- Capture live video using a USB webcam.
- Stream camera footage over a local network.
- Learn OpenCV and C++ for video processing.
- Explore motion detection using Motion.
- Configure a web-based surveillance dashboard.
- Experiment with secure remote access.

## 2. Hardware Requirements

| Component | Purpose |
|---|---|
| Raspberry Pi 5 | Main processing unit |
| MicroSD Card (32 GB recommended) | Operating system and storage |
| Logitech C270 USB Webcam | Live video capture |
| Raspberry Pi Power Supply | Power source |
| Wi-Fi / Ethernet | Network connectivity |

**Optional components:**
- Raspberry Pi case
- Cooling fan or heatsink
- Camera stand or mounting bracket
- External storage device

## 3. Software Requirements

| Software | Purpose |
|---|---|
| Raspberry Pi OS / Debian Linux | Operating system |
| C++17 | Application development |
| OpenCV | Video capture and processing |
| CMake | Project compilation |
| GCC / G++ | C++ compiler |
| cpp-httplib | HTTP server |
| Motion | Motion detection |
| motionEye | Web-based camera interface |
| Tailscale | Optional remote connectivity |

### Tested Environment

The project was developed and tested using:

- Raspberry Pi 5
- Debian GNU/Linux 13 (Trixie)
- Python 3.13.5
- OpenCV
- Motion 4.7.0
- motionEye 0.44.0

Software versions may differ depending on the operating system.

---

# 4. Raspberry Pi Initial Setup

### Step 1: Install Raspberry Pi OS

1. Download [Raspberry Pi Imager](https://www.raspberrypi.com/software/).
2. Insert your microSD card into your computer.
3. Open Raspberry Pi Imager.
4. Select Raspberry Pi 5.
5. Choose Raspberry Pi OS (64-bit).
6. Configure the hostname, username, password and Wi-Fi connection.
7. Enable SSH if you plan to access the Pi remotely.
8. Write the operating system to the microSD card.
9. Insert the card into your Raspberry Pi and power it on.

### Step 2: Connect to the Raspberry Pi

You can access your Raspberry Pi in any of the following ways.

**Method 1: Raspberry Pi Connect**

1. Visit https://connect.raspberrypi.com/
2. Sign in to your Raspberry Pi account.
3. Connect your Raspberry Pi to your account.
4. Open the Devices section.
5. Select your device and choose Remote Shell to access its terminal.

You can also use Screen Sharing to access the graphical desktop.

**Method 2: Monitor, Keyboard and Mouse**

1. Connect a monitor using the micro-HDMI port.
2. Connect a keyboard and mouse through USB.
3. Power on the Raspberry Pi.
4. Open Terminal from the desktop.

**Method 3: SSH (Remote Terminal)**

SSH allows you to access your Raspberry Pi from another computer without connecting a monitor or keyboard.

1. Ensure SSH is enabled on the Raspberry Pi.
2. Connect both devices to the same network.
3. Open Terminal on your computer.
4. Find the Raspberry Pi's IP address using:

```bash
hostname -I
```

5. Connect using:

```bash
ssh <username>@<raspberry_pi_ip>
```

For example:

```bash
ssh pi@192.168.1.100
```

Replace the username and IP address with your actual details.

You are now connected to your Raspberry Pi!

### Step 3: Update the System

Open the Raspberry Pi terminal and execute:

```bash
sudo apt update
sudo apt upgrade -y
```

Install basic utilities:

```bash
sudo apt install -y git curl wget vim htop unzip
```

### Step 4: Verify the System

Check the operating system:

```bash
cat /etc/os-release
```

Check the processor architecture:

```bash
uname -m
```

For a 64-bit Raspberry Pi 5, the expected architecture is:

```text
aarch64
```

---

# 5. USB Webcam Setup

Connect your Logitech USB webcam to the Raspberry Pi.

Install the Video4Linux utilities:

```bash
sudo apt install -y v4l-utils
```

Check whether the webcam is detected:

```bash
ls /dev/video*
```

List connected cameras:

```bash
v4l2-ctl --list-devices
```

Inspect camera information:

```bash
v4l2-ctl -d /dev/video0 --all
```

To view supported resolutions and formats:

```bash
v4l2-ctl -d /dev/video0 --list-formats-ext
```

If the webcam is detected as `/dev/video0`, it is ready to be used by OpenCV or Motion.

**Note:** The camera device number may differ depending on the connected hardware.

---

# 6. Installing OpenCV and C++ Development Tools

OpenCV is used to capture and process images from the USB webcam.

### Step 1: Install the dependencies

Run:

```bash
sudo apt install -y \
    build-essential \
    cmake \
    pkg-config \
    libopencv-dev \
    libcpp-httplib-dev
```

These packages provide:

- GCC and G++ – C++ compilation.
- CMake – Project build configuration.
- OpenCV – Video capture and image processing.
- cpp-httplib – HTTP server functionality.

### Step 2: Verify OpenCV

```bash
pkg-config --modversion opencv4
```

### Step 3: Verify the C++ compiler

```bash
g++ --version
```

### Step 4: Verify CMake

```bash
cmake --version
```

**Note:** cpp-httplib is installed as a system dependency. You do not need to download `httplib.h` separately when using the Debian development package.

---

# 7. Installing Motion and motionEye

PiSpy also explores a dedicated surveillance setup using Motion and motionEye.

### What are Motion and motionEye?

- **Motion:** A Linux-based motion detection program that monitors camera input and detects movement.
- **motionEye:** A web-based interface for configuring and managing Motion cameras.

Together, they provide a convenient surveillance dashboard.

### Step 1: Install Motion

```bash
sudo apt update
sudo apt install -y motion ffmpeg
```

Verify the installation:

```bash
motion -h
```

### Step 2: Install Python prerequisites

```bash
sudo apt install -y ca-certificates curl python3 python3-venv
```

### Step 3: Create a virtual environment

Recent Debian versions restrict system-wide Python package installations. A virtual environment keeps motionEye's Python dependencies separate from the system.

Run:

```bash
sudo python3 -m venv --upgrade-deps /opt/motioneye
```

### Step 4: Install motionEye

```bash
sudo /opt/motioneye/bin/pip install motioneye
```

### Step 5: Initialize motionEye

```bash
sudo /opt/motioneye/bin/motioneye_init
```

### Step 6: Start motionEye

```bash
sudo systemctl enable --now motioneye
```

Check the service:

```bash
sudo systemctl status motioneye
```

### Step 7: Access the Dashboard

Find the Raspberry Pi's IP address:

```bash
hostname -I
```

Open a browser on another device connected to the network:

```text
http://<RASPBERRY_PI_IP>:8765
```

The motionEye dashboard should now be accessible.

For the initial login, follow the current motionEye instructions. Set a strong administrator password before using the dashboard.

### Step 8: Configure the Camera

Inside the motionEye dashboard:

1. Add a camera.
2. Select the connected USB webcam.
3. Configure the resolution and frame rate.
4. Enable motion detection.
5. Configure recording and storage settings.
6. Save the configuration.

**Important:** motionEye and the custom C++ application are independent implementations. Do not run both against the same webcam simultaneously unless you have configured separate camera devices.

---

# 8. Building the C++ Live Streaming Application

This implementation uses OpenCV and cpp-httplib to create a simple web-based live camera stream.

### How It Works

```text
USB Webcam
    |
    v
OpenCV Video Capture
    |
    v
Frame Processing
    |
    v
JPEG Encoding
    |
    v
C++ HTTP Server
    |
    +---- /        -> Web Interface
    |
    +---- /stream  -> MJPEG Stream
    |
    v
Web Browser
```

### Step 1: Clone the Repository

```bash
git clone https://github.com/robo-dev-komal/PiSpy.git
```

Enter the project directory:

```bash
cd PiSpy
```

### Step 2: Create the Build Directory

```bash
mkdir build
cd build
```

### Step 3: Configure the Project

```bash
cmake ..
```

### Step 4: Compile the Application

```bash
make -j$(nproc)
```

### Step 5: Run PiSpy

```bash
./cctv_stream
```

You should see:

```text
CCTV server running.
Open http://<your-pi-ip>:8080 in a browser on the same network.
```

### Step 6: Access the Live Camera Feed

Find the Raspberry Pi's IP address:

```bash
hostname -I
```

Open the following address on another device connected to the same network:

```text
http://<RASPBERRY_PI_IP>:8080
```

To access the direct MJPEG stream:

```text
http://<RASPBERRY_PI_IP>:8080/stream
```

**Congratulations! Your custom PiSpy streaming server is running.**

### Current Application Configuration

| Parameter | Value |
|---|---|
| Camera device | 0 |
| Resolution | 640 × 480 |
| JPEG quality | 70 |
| Frame delay | 50 ms |
| Server port | 8080 |

These values reflect the current C++ implementation.

---

# 9. Remote Access Using Tailscale

Tailscale allows devices to communicate through a private network, even when they are connected to different internet connections.

It can be used to access PiSpy remotely.

### Step 1: Install Tailscale

Visit:

https://tailscale.com/download

Follow the installation instructions for Raspberry Pi OS / Debian.

### Step 2: Authenticate

```bash
sudo tailscale up
```

Follow the authentication link displayed in the terminal.

### Step 3: Check Connectivity

```bash
tailscale status
```

### Step 4: Access PiSpy Remotely

For private access, use Tailscale Serve.

For HTTPS access outside your private tailnet, Tailscale Funnel can be configured separately.

Official documentation:

https://tailscale.com/docs/features/tailscale-funnel

**Security:** The current C++ streaming server does not include user authentication. Do not expose its port directly to the public internet. Use appropriate access controls before making a camera stream remotely accessible.

Never upload passwords, authentication keys, private IP addresses or other confidential configuration details to GitHub.

---

# 10. Troubleshooting

| Problem | Possible solution |
|---|---|
| Webcam not detected | Check USB connection and `/dev/video*` |
| OpenCV cannot open camera | Verify camera index and device permissions |
| OpenCV not found | Install `libopencv-dev` |
| CMake configuration fails | Check `CMakeLists.txt` and dependencies |
| Port 8080 unavailable | Check whether another process is using the port |
| motionEye dashboard inaccessible | Check `systemctl status motioneye` |
| Video stream not loading | Verify camera connection, server status and network |

Useful commands:

Check connected cameras:

```bash
v4l2-ctl --list-devices
```

Check port 8080:

```bash
sudo ss -ltnp | grep :8080
```

Check motionEye logs:

```bash
sudo journalctl -u motioneye -n 50
```

---

# 11. Future Improvements

PiSpy can be extended with several additional features:

- Motion-triggered video recording.
- Automatic image and video capture.
- Multiple camera support.
- Secure user authentication.
- Improved live monitoring dashboard.
- Email and notification alerts.
- AI-based object detection.
- Improved storage management.
- Automatic startup using systemd.
- Mobile-friendly camera interface.

---

# 12. References

- [Raspberry Pi Documentation](https://www.raspberrypi.com/documentation/)
- [OpenCV](https://opencv.org/)
- [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- [Motion](https://motion-project.github.io/)
- [motionEye](https://github.com/motioneye-project/motioneye)
- [Tailscale](https://tailscale.com/)

---

**Developed as a Raspberry Pi and computer vision engineering project.**

*PiSpy – Making remote surveillance accessible through embedded computing and open-source software.*
