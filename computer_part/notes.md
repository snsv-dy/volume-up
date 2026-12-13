# TODO: Add os/ to git. I zmień nazwę na tp

# Circular buffer:
https://embeddedartistry.com/blog/2017/05/17/creating-a-circular-buffer-in-c-and-c/

Before we proceed, we should take a moment to discuss the method we will use to determine whether or buffer is full or empty.

Both the “full” and “empty” cases of the circular buffer look the same: head and tail pointer are equal. There are two approaches to differentiating between full and empty:

    “Waste” a slot in the buffer:
        Full state is head + 1 == tail
        Empty state is head == tail
    Use a bool flag and additional logic to differentiate states::
        Full state is full
        Empty state is (head == tail) && !full

# Linux Driver
## Materiały:
* https://www.apriorit.com/dev-blog/195-simple-driver-for-linux-os#building-kernel
* https://www.beyondlogic.org/usbnutshell/usb2.shtml
* https://crescentro.se/posts/writing-drivers/
* https://stackoverflow.com/questions/22632713/how-to-write-a-simple-linux-device-driver
* https://docs.kernel.org/driver-api/usb/usb.html
* https://docs.kernel.org/driver-api/usb/writing_usb_driver.html
* https://docs.kernel.org/userspace-api/gpio/sysfs.html (sysfs gpio [obsolete don't use outside of interview take home tasks])
* http://www.linux-usb.org/gadget/ (Will this be able to mock a device?)
* https://www.kernel.org/doc/html/v4.19/driver-api/usb/gadget.html
* https://github.com/xairy/raw-gadget
* https://docs.kernel.org/usb/gadget_configfs.html
* https://www.reactivated.net/writing_udev_rules.html
* https://github.com/piersfinlayson/tinyusb-vendor-example
* https://unix.stackexchange.com/questions/44308/understanding-udev-rules-and-permissions-in-libusb
* https://elixir.bootlin.com/linux/v7.2/source/drivers/usb/usb-skeleton.c <- Usb driver I think.
* https://github.com/martinezjavier/ldd3
* https://www.subrat.info/build-kernel-and-userspace/ <-- Spróbuj to, zanim buildroot
* https://buildroot.org/downloads/manual/manual.html#rootfs-custom
* https://github.com/xairy/raw-gadget
* https://docs.kernel.org/usb/gadget_serial.html <-- skompiluj kernel z obsługą /sys/debug czy coś, i dodaj sterownik usbserial??
* https://docs.kernel.org/driver-api/usb/anchors.html
TODO: Opisz jak skonfigurować kernela, żeby połączyć tego gadgeta ze sterownikiem usbserial.
* https://austinmarton.wordpress.com/2011/09/14/sending-raw-ethernet-packets-from-a-specific-interface-in-c-on-linux/

===============================================================

## Komendy:
* sudo cat /sys/kernel/debug/usb/devices
* lsusb -s 001:006 -v
* udevadm monitor
* sudo udevadm info -a -n /dev/bus/usb/<bus>/<device>
* udev rule dla dostępu bez roota: 
    SUBSYSTEM=="usb", \
    ATTRS{idVendor}=="cafe", \
    ATTRS{idProduct}=="4013", \
    MODE="0666", \
    TAG+="uaccess"
* usbip
* dmesg -w
* mount -t debugfs none /sys/kernel/debug/
* xxd -c 1 /dev/skel0 # Bo komenda od 
* pulseaudio --daemonize=yes --system=no --disallow-module-loading=1
# RUN+="/bin/sh /home/user1/udev-script.sh", \
# ACTION=="add", \
SUBSYSTEM=="usb", \
    ATTRS{idVendor}=="cafe", \
    ATTRS{idProduct}=="4013", \
    MODE="0666", \
    TAG+="uaccess"


===============================================================

## Kernel linuxa:
* arch/x86/boot/bzImage
qemu-system-x86_64 \
-kernel ./arch/x86/boot/bzImage \
-hda ./image/ubuntu-18.04-minimal-cloudimg-amd64.img \
-append "console=ttyS0 init=/sbin/init root=/dev/sda1" \
-cdrom image/cidata.iso \
-device e1000,netdev=net0 -netdev user,id=net0,hostfwd=tcp::5555-:22 \
-nographic \
-m 512
* https://radiki.dev/posts/qemu-setup-for-kernel-dev-1/
* https://dev.to/clobrano/test-kernel-changes-on-qemu-1j5e
* https://dev.to/franzwong/mount-share-folder-in-qemu-with-same-permission-as-host-2980
* https://virtio-fs.gitlab.io/howto-qemu.html (Kernel musi być zbudowany z opcją VIRTIO_FS)
* KERNELDIR=/home/jacek/programy/linux_kernel/linux make
* https://serverfault.com/a/330740 <-- ssh without password
* https://wiki.alpinelinux.org/wiki/OpenRC
* rc-update add klogd boot
* dd if=/dev/random of=/dev/scull0 bs=1k count=10k
* https://superuser.com/questions/383695/login-with-ssh-user-that-has-no-password-set
* configfs gadget with functionfs
    1. configure configFS
    2. mount and configure functionFS
    3. and then `echo dummy_udc.0 > UDC`
* https://docs.kernel.org/kbuild/modules.html#:~:text=located%2E-,MO%3D%24BUILD%5FDIR (module build objects in separate directory)

===============================================================

## Plan:
1. libUsb na komputerze & tinyUsb na urządzeniu
    b. pierw spróbować obsłużyć np klawiaturę przez libusb??
        [x]1. Znajdź pico przez libusb
        [x]2. otwórz
        [x]3. Prześlij/odbierz dane.
        -> 4. Połącz usb_protocol_basic i audio.c
        ----
        1. To samo z gadgetem, może przez ten interfejs configfs (https://docs.kernel.org/usb/gadget_configfs.html)
    a. jak zamockować urządzenie usb do testowania?
    c. co to jest udev, modprobe, ioctl
2. profit (Sterownik usb dla linuxa)
3. własna implementacja usb na urządzeniu???
4. 2 konfiguracje (dla sterownika i klawiatura hid [dla play/pause, mute i jeśli nie połączy się ze sterownikiem])ŚP przetwórstwa rolnego w Polsce, zostały one zainwestowane w 100%. Zdecydowana większość wsparcia ze środków europejskich idzie na pol
(Co to jest tam powyżej? xD)

===============================================================
## Protokół usb

Driver devices:
* /dev/volumeknob       - Interrupt in and out
<!-- * /dev/volumeknob-bulk  - Bulk out (write only) -->

### Device -> host

{
    uint8_t action (INC5, INC1, ..., see ../usb_format.h)
}1B

read /dev/volumeknob in userspace driver part

### Host -> device
{
    uint8_t action (Volume change only)
    uint8_t volume (0 - 100)
} 5B

write to /dev/volumeknob in userspace driver part

## audio.c structs/protocol

[
    from device = [value of enum from usb_part/usb_format.h if for audio.c
                   otherwise, should be handled by the driver, and from then kill audio.c if necessary]
                   * As of this commit, the shutdown is done by sending ACTION_DEVICE_SHUTDOWN, and then audio.c ends driver thread.
    internal command [COMMAND_INCORRECT, STATE_UPDATING_OBJECTS, STATE_SETTING_VOLUME, 
                      STATE_SHUTTING_DOWN]
]


### Różne rzeczy

0. Do we store state in driver or, userspace program and driver just passes messages?

1. userspace waits for device.
2. Dev connected
3. userspace sends system volume [dev state uninitialized]
    3.1. How to detect such device appearing in system?
4. dev responds with ack action [dev state initialized]
5. ... w przyszłości będzie inicjalizowany youtube i może deinicjalizowany

1. userspace(program) crashes.
2. userspace opens, sees that device is present
3. same as before?? (shouldn't matter actually)

1. Dev disconnects? [dev state uninitialized]
2. same as first case?

1. driver crashes (is possible, without system crashing?)

===============================================================
## Progress

Legenda:
[x] - Skończone
->  - W trakcie

// Najpierw:
// [x] 1. Module opens usb device
//     1.1 Zrób program do mockowania urządzenia z functionFS, na podstawie tools/usb/ffs-aio-example
//     1.2 Na początek bulk ep
//     1.3 A potem interrupt, i wtedy można testować interrupta po stronie sterownika jak rzecze punkt 2.
// [x] 1.4 Folder build na te wygenerowane obiekty, bo zaraz zwariuję.
//         https://docs.kernel.org/kbuild/modules.html#:~:text=located%2E-,MO%3D%24BUILD%5FDIR
//     1.5* Buildroot build that mounts debugfs on boot
//     2. Reads on interrupt data
// [x]    2.1 Adapt read in usb_skel
// [x]    2.2 Adapt write in gadgetfs_handler
// [x]    2.4 Write userspace interface to the driver
//            (Może wystarczy zmodyfikować audio.c ??)
//            (albo jakiś osobny plik/program najpierw, łatwo integrowalny z audio.c później, + rodzaj notyfikacji gdy urządzenie się odłącza/podłącza w trakcie działania programu)
// [x]    2.8 Start driver on device connect. (udev rule probably)
// [x]    2.9 Integrate device interfacing part with audio.c
//        2.7 
//        2.5 Tests for userspace driver
//            2.5.1 Unit: Read/write normally, device disconnects
//            2.5.2 Integration/e2e: device reconnects, 
//        2.6 Tests for audio.c???
// [x] 3. wysyłanie po interrupcie, (zostało wywołać volumeChanged w odpowiednim miejscu audio.c).
//        3.1 Adapt write in usb_skel (danymi będzie poziom głośności)
// [x] 4. Przetestowanie audio.c odpalane z udeva
// [x? 5. (Działa, ale nie automatycznie) Budowanie na docelowym systemie + instalowanie i uruchamianie
           5.1. Zostało uruchamianie modułu wraz z systemem + budowanie po aktualizacji.
//     x. gui do odpalania skryptów (parsowanie basha?)
// [x? 6. Przetestowanie, czy aby na pewno działa. (Nie rozwali komputera)
//     7. Program się nie zamyka przy ctrl+c
// --> 8. 2 impulsatory
//     -. 
//     -. Drugi interfejs USB hid, dla przycisków play/pause, mute.
//     -. Wyświetlanie głośności na 7segmentowym ekranie
// Kolejnie:
// Ostatecznie:
// 1. Hotplug
// 2. Sink inputy itp
// ===============
// [x] Testowanie na virtualnej mazsynie?
// [x] mockowanie urządzenia gadgetem? czy tym co kiedyś patrzyłeś.
//     Sterownik windowsa? (resume driven dev)
//     To w sumie mogłoby działać jak serial driver, ale już niech będzie, jako że to jest resume driven development.

# Config (może być niekompletny)
<!-- TODO: Włącz .config jako plik śledzony przez gita -->
## Linux menuconfig
CONFIG_CONFIGFS_FS
CONFIG_USB_CONFIGFS_F_FS
CONFIG_USB_GADGET
CONFIG_USB_DUMMY_HCD
CONFIG_USB_FUNCTIONFS
CONFIG_USB_GADGETFS