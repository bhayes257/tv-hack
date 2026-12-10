"""Send one Samsung IR code through the ESP32 (firmware/ir_remote) and print its reply.

Usage: python3 tools/send.py E0E040BF [port]
Opening the port resets the ESP32, so this waits for it to boot before sending.
Standard library only (no pyserial needed).
"""
import os, sys, termios, time

code = sys.argv[1]
port = sys.argv[2] if len(sys.argv) > 2 else "/dev/cu.usbserial-0001"

fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
a = termios.tcgetattr(fd)
a[0] = 0; a[1] = 0; a[3] = 0
a[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
a[4] = a[5] = termios.B115200
termios.tcsetattr(fd, termios.TCSANOW, a)
termios.tcflush(fd, termios.TCIOFLUSH)  # drop stale output buffered while the port was closed

def read_for(seconds):
    buf = b""
    end = time.time() + seconds
    while time.time() < end:
        try:
            buf += os.read(fd, 4096)
        except BlockingIOError:
            time.sleep(0.02)
    return buf.decode("utf-8", "replace")

boot = read_for(2.5)  # board resets when the port opens
termios.tcflush(fd, termios.TCIFLUSH)
os.write(fd, ("SEND " + code + "\n").encode())
reply = read_for(1.5)
os.close(fd)
for ln in reply.replace("\r", "").splitlines():
    if ln.startswith(("SENT", "HEARD")):
        print(ln)
