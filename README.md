# KProbe-based Linux Keylogger

A simple Linux kernel module keylogger that uses **kprobes** to hook into kernel functions and log keystrokes via `dmesg`.[web:1][web:6]

> ⚠️ For educational use only.  
> Do not run this on systems without explicit permission.

---

## Requirements

- Linux system with kernel headers installed for the running kernel.[web:7][web:10]  
- `make` and a working C toolchain (e.g. `gcc`).[web:7]  
- Root access to load/unload kernel modules.[web:20]

---

## Build

From the project root:

```bash
make
```
## Load and View Logs

Insert the module:

```bash
sudo insmod keylogger.ko
```
Follow the keylogger output in the kernel log:
```bash
sudo dmesg -w | grep "KPROBE_KEY"
```
