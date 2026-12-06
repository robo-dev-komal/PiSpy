# PiSpy – Raspberry Pi Surveillance & Live Streaming System

<p align="center">
  <strong>A lightweight, Raspberry Pi-powered surveillance system with real-time webcam streaming, motion detection and remote monitoring.</strong>
</p>

---

## 1. Introduction

**PiSpy** is a Raspberry Pi-based surveillance project designed to capture live video from a USB webcam and make it accessible through a web browser.

The project explores two approaches to building a low-cost surveillance system:

- **OpenCV + C++:** A custom-built HTTP server that captures webcam frames and streams them using MJPEG.
- **Motion + motionEye:** A surveillance solution offering a web-based interface, motion detection and camera management.

The project was developed using a Raspberry Pi 5 and a Logitech USB webcam, running Debian-based Linux.

### Project objectives

- Build an affordable surveillance system using a Raspberry Pi.
- Capture live video through a USB webcam.
- Stream video over a local network.
- Explore computer vision using OpenCV.
- Implement motion detection using Motion.
- Configure a web-based surveillance dashboard.
- Experiment with secure remote access using Tailscale.

## 2. Features

| Feature | Description |
|---|---|
| Live video streaming | View the camera feed in a browser |
| USB webcam support | Capture video through a connected USB camera |
| MJPEG streaming | Stream JPEG frames over HTTP |
| Motion detection | Detect movement using Motion |
| Web dashboard | Manage the camera through motionEye |
| Remote monitoring | Experiment with remote access using Tailscale |
| Lightweight implementation | Designed to run on Raspberry Pi hardware |

## 3. Hardware Requirements

The following components are required for the basic setup.

| Component | Purpose |
|---|---|
| Raspberry Pi 5 | Main processing unit |
| MicroSD card (32 GB or higher recommended) | Operating system and project storage |
| USB webcam (Logitech C270 or compatible) | Captures live video |
| Raspberry Pi power supply | Provides stable power |
| Wi-Fi or Ethernet connection | Network communication |
| USB cable / adapter | Connects the webcam if required |

### Optional components

- Raspberry Pi case
- Cooling fan or heatsink
- Ethernet cable
- External storage
- Camera mounting stand

## 4. Software Requirements

| Software | Purpose |
|---|---|
| Raspberry Pi OS / Debian Linux | Operating system |
| C++17 | Programming language for custom streaming |
| OpenCV | Webcam capture and image processing |
| CMake | Build configuration |
| GCC / G++ | C++ compiler |
| cpp-httplib | Lightweight HTTP server library |
| Motion | Motion detection engine |
| motionEye | Web-based surveillance interface |
| Tailscale | Optional remote connectivity |

**Tested project environment:** Raspberry Pi 5, Debian GNU/Linux 13 (Trixie), Python 3.13.5, OpenCV, Motion and motionEye 0.44.0.

Versions and compatibility may differ on other systems.

---

# 5. Initial Raspberry Pi Setup

### Step 1: Install the operating system

1. Download Raspberry Pi Imager:
   https://www.raspberrypi.com/software/
2. Insert the microSD card into your computer.
3. Open Raspberry Pi Imager.
4. Select Raspberry Pi 5 as the device.
5. Select Raspberry Pi OS (64-bit), or another compatible Debian-based 64-bit OS.
6. Configure:
   - Hostname
   - Username and password
   - Wi-Fi credentials
   - SSH access
7. Write the operating system to the microSD card.
8. Insert the card into the Raspberry Pi and power it on.

A headless setup is also possible using SSH, without a monitor, keyboard or mouse.

### Step 2: Connect to the Raspberry Pi

There are multiple ways to access your Raspberry Pi. Choose whichever method is convenient.

**Method 1: Using Raspberry Pi Connect (Remote Access)**

Raspberry Pi Connect allows you to access your Raspberry Pi desktop or terminal directly through a web browser.

1. Make sure your Raspberry Pi is connected to the internet.
2. Open the Raspberry Pi Connect website: https://connect.raspberrypi.com/
3. Sign in using your Raspberry Pi account.
4. Link your Raspberry Pi to your account and enable Raspberry Pi Connect.
5. Open the **Devices** tab.
6. Select your Raspberry Pi and choose **Remote Shell** to access its terminal.

You can also select Screen Sharing if you want to access the complete desktop.

**Method 2: Using a Monitor, Keyboard and Mouse**

If you have a monitor and peripherals:

1. Connect the monitor to the Raspberry Pi using its micro-HDMI port.
2. Connect a keyboard and mouse through USB.
3. Power on the Raspberry Pi.
4. Open the Terminal application from the desktop.

**Method 3: Using SSH (Remote Terminal Access)**

SSH allows you to access your Raspberry Pi terminal from another computer without requiring a monitor, keyboard or mouse.

1. Ensure that your computer and Raspberry Pi are connected to the same network.
2. Enable SSH on the Raspberry Pi. You can enable it through Raspberry Pi Imager or by running `sudo raspi-config` and navigating to Interface Options → SSH.
3. Open Terminal on your computer.
4. Find the Raspberry Pi's IP address. If you have access to its terminal, run:

```bash
hostname -I
```

5. Connect using SSH:

```bash
ssh <username>@<raspberry_pi_ip>
```

Replace `<username>` with your Raspberry Pi username and `<raspberry_pi_ip>` with its IP address.

For example:

```bash
ssh pi@192.168.1.100
```

Accept the host key confirmation if prompted, then enter your Raspberry Pi password.

**You are now connected to your Raspberry Pi!**

---

### Step 3: Open the Terminal and Update the System

Once connected through any of the above methods, open the Terminal and execute the following commands.

Update the package lists:

```bash
sudo apt update
```

Upgrade the installed packages:

```bash
sudo apt upgrade -y
```

Install essential development and system utilities:

```bash
sudo apt install -y \
    git \
    curl \
    wget \
    vim \
    htop \
    unzip
```

### Step 4: Verify the Raspberry Pi Environment

Check the operating system:

```bash
cat /etc/os-release
```

Check the processor architecture:

```bash
uname -m
```

For a 64-bit Raspberry Pi 5, the expected output is:

```text
aarch64
```

Your Raspberry Pi is now ready for the installation of the software and dependencies required by PiSpy.

### Step 3: Update the system

```bash
sudo apt update
sudo apt upgrade -y
```

Install basic utilities:

```bash
sudo apt install -y \
    git \
    curl \
    wget \
    vim \
    htop \
    unzip
```

---

# 6. USB Webcam Setup

Connect the USB webcam to the Raspberry Pi.

Install video device utilities:

```bash
sudo apt install -y v4l-utils
```

List the available video devices:

```bash
v4l2-ctl --list-devices
```

Check whether the webcam is detected:

```bash
ls -l /dev/video*
```

Inspect the camera capabilities:

```bash
v4l2-ctl -d /dev/video0 --all
```

If the webcam is detected as `/dev/video0`, it can be accessed by OpenCV and Motion.

**Note:** If multiple cameras are connected, the device number may differ.

---

# 7. Installing OpenCV and C++ Development Tools

OpenCV is used to capture and process webcam frames.

### Step 1: Install the required packages

```bash
sudo apt install -y \
    build-essential \
    cmake \
    pkg-config \
    libopencv-dev
```

### Step 2: Verify OpenCV installation

```bash
pkg-config --modversion opencv4
```

This should display the installed OpenCV version.

### Step 3: Verify the C++ compiler

```bash
g++ --version
```

### Step 4: Verify CMake

```bash
cmake --version
```

### Step 5: Obtain cpp-httplib

The C++ streaming implementation uses `httplib.h` from the cpp-httplib project.

Official repository:

https://github.com/yhirose/cpp-httplib

Download the header and place it in the project's include directory, then configure the compiler's include path accordingly.

---

# 8. Installing Motion and motionEye

PiSpy also explores a dedicated surveillance implementation using Motion and motionEye.

### What are Motion and motionEye?

**Motion** is a software-based motion detection engine. It monitors camera input and detects changes in the captured video.

**motionEye** is a web-based interface for managing Motion and configuring surveillance cameras.

Together, they provide a more complete surveillance management environment.

### Step 1: Install Motion

```bash
sudo apt update

sudo apt install -y \
    motion \
    ffmpeg \
    v4l-utils
```

Check the installed version:

```bash
motion -h
```

### Step 2: Install Python prerequisites

Recent Debian-based distributions restrict system-wide Python package installation.

To avoid modifying the system Python environment, use a virtual environment.

```bash
sudo apt install -y \
    ca-certificates \
    curl \
    python3 \
    python3-venv
```

### Step 3: Create a motionEye virtual environment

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

This initializes the configuration and systemd service.

### Step 6: Start the service

```bash
sudo systemctl enable --now motioneye
```

Check its status:

```bash
sudo systemctl status motioneye
```

### Step 7: Open the motionEye dashboard

From another device connected to the same network, open:

```text
http://<RASPBERRY_PI_IP>:8765
```

Replace `<RASPBERRY_PI_IP>` with the Raspberry Pi's local IP address.

For the initial setup, consult the current motionEye installation instructions regarding default credentials. Set strong passwords for both administrator and surveillance accounts immediately.

### Step 8: Configure the camera

Inside the motionEye dashboard:

1. Add a camera.
2. Select the appropriate camera device.
3. Configure the resolution.
4. Set the desired frame rate.
5. Configure motion detection.
6. Set recording and storage preferences.
7. Save the configuration.

---

# 9. Building the Custom C++ Streaming Server

This is the second implementation of PiSpy.

It uses OpenCV to capture frames from a USB webcam and cpp-httplib to serve the video stream through HTTP.

### Project architecture

```text
USB Webcam
    |
    v
OpenCV VideoCapture
    |
    v
Frame Capture
    |
    v
JPEG Encoding
    |
    v
C++ HTTP Server
    |
    +---- /        -> Web Interface
    |
    +---- /stream  -> MJPEG Video
    |
    v
Web Browser
```

### Step 1: Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/PiSpy.git

cd PiSpy
```

### Step 2: Configure the C++ project

Ensure that the project contains:

- `main.cpp`
- `CMakeLists.txt`
- `httplib.h`

The CMake configuration must point to the actual location of `main.cpp` and the httplib header.

### Step 3: Create a build directory

```bash
mkdir build

cd build
```

### Step 4: Configure the project

```bash
cmake ..
```

### Step 5: Compile the program

```bash
make -j$(nproc)
```

### Step 6: Run the server

```bash
./cctv_stream
```

Expected startup message:

```text
CCTV server running.
Open http://<your-pi-ip>:8080
```

### Step 7: Access the video feed

Find the Raspberry Pi's IP address:

```bash
hostname -I
```

Open the following address in a browser:

```text
http://<RASPBERRY_PI_IP>:8080
```

The browser displays the custom PiSpy live video interface.

The direct MJPEG endpoint is:

```text
http://<RASPBERRY_PI_IP>:8080/stream
```

**Current implementation settings:**

| Parameter | Value |
|---|---|
| Camera index | 0 |
| Resolution | 640 × 480 |
| JPEG quality | 70 |
| Target frame delay | 50 ms |
| HTTP port | 8080 |

These are the settings in the current uploaded C++ implementation.

---

# 10. Remote Access Using Tailscale

PiSpy also explores remote camera access using Tailscale.

Tailscale creates a private network between connected devices.

Two approaches are possible:

- **Tailscale Serve:** Access a service privately from devices in your tailnet.
- **Tailscale Funnel:** Make a service accessible through an HTTPS URL to users outside your tailnet.

### Step 1: Install Tailscale

Follow the official installation instructions:

https://tailscale.com/download

### Step 2: Authenticate the Raspberry Pi

```bash
sudo tailscale up
```

Follow the authentication instructions.

### Step 3: Check connectivity

```bash
tailscale status
```

### Step 4: Configure remote access

For private access, configure Tailscale Serve.

For public HTTPS access, Funnel can be configured after enabling it in the tailnet policy.

Refer to:

https://tailscale.com/docs/features/tailscale-funnel

**Security warning:** The C++ HTTP server and camera stream do not implement application-level authentication. Do not expose them directly to the public internet. Use appropriate access controls, authentication and a secure proxy before sharing any camera feed.

Never commit authentication keys, passwords, private IP information or Tailscale configuration secrets to GitHub.

---

# 11. Troubleshooting

### Problem 1: Webcam not detected

Check:

```bash
ls /dev/video*
```

Then:

```bash
v4l2-ctl --list-devices
```

Check the USB connection and device permissions.

### Problem 2: OpenCV cannot open the camera

Check the camera index in the source code:

```cpp
cv::VideoCapture cap(0);
```

Try another index if multiple video devices are connected.

Ensure another process is not already using the webcam.

### Problem 3: CMake cannot find OpenCV

Install the development package:

```bash
sudo apt install libopencv-dev
```

Verify:

```bash
pkg-config --modversion opencv4
```

### Problem 4: Port 8080 is unavailable

Check whether another process is using it:

```bash
sudo lsof -i :8080
```

### Problem 5: motionEye dashboard is inaccessible

Check the service:

```bash
sudo systemctl status motioneye
```

Inspect its logs:

```bash
sudo journalctl -u motioneye -n 50
```

### Problem 6: Video feed is not loading

Check:

- Whether the webcam is connected.
- Whether the server is running.
- Whether the correct IP address is being used.
- Whether the correct port is open.
- Whether the camera is already in use by another application.

---

# 12. Important Notes

- The C++ streaming server and motionEye are separate implementations.
- Both implementations may compete for the same webcam. Stop one before starting the other unless using separate camera devices.
- The current C++ implementation is a basic MJPEG streaming server, not a complete authenticated surveillance application.
- Remote access must be configured carefully.
- Performance depends on camera capability, network bandwidth and Raspberry Pi configuration.

# 13. Future Improvements

PiSpy can be expanded with the following features:

- Motion-triggered video recording.
- Automatic snapshot capture.
- Secure user authentication.
- Live monitoring dashboard.
- Recording playback.
- Camera configuration interface.
- Email or notification alerts.
- Multiple camera support.
- Object detection using AI.
- Improved storage management.
- Automatic startup using systemd.
- Mobile-friendly monitoring interface.

# 14. Acknowledgements and References

This project uses the following open-source technologies:

- [Raspberry Pi Documentation](https://www.raspberrypi.com/documentation/)
- [OpenCV](https://opencv.org/)
- [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- [Motion](https://motion-project.github.io/)
- [motionEye](https://github.com/motioneye-project/motioneye)
- [Tailscale](https://tailscale.com/)

---

**Developed as a Raspberry Pi and computer vision engineering project.**

*PiSpy – Making remote surveillance accessible through embedded computing and open-source software.*
