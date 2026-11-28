// SPDX-License-Identifier: GPL-2.0
/* Acer CLV0001/DCHU RGB keyboard controller. */
#include <linux/module.h>
#include <linux/acpi.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/kernel.h>

#define DRIVER_NAME "acer_kbd_rgb"
#define DEVICE_NAME "acer_kbd_rgb"
#define CLASS_NAME  "acer_kbd_rgb"

static int major;
static struct class *kbd_class;
static acpi_handle dchu_handle;

static guid_t rgb_guid = GUID_INIT(
    0x93f224e4, 0xfbdc, 0x4bbf,
    0xad, 0xd6, 0xdb, 0x71, 0xbd, 0xc0, 0xaf, 0xad);

struct kbd_color { const char *name; u8 g,r,b; };
static const struct kbd_color colors[] = {
    {"off",0x00,0x00,0x00}, {"red",0x00,0xFF,0x00},
    {"orange",0x7F,0xFF,0x00}, {"yellow",0xFF,0xFF,0x00},
    {"lime",0xFF,0x7F,0x00}, {"light-green",0xFF,0x3F,0x00},
    {"green",0xFF,0x00,0x00}, {"green-cyan",0xFF,0x00,0x46},
    {"cyan",0xFF,0x00,0xC8}, {"light-blue",0x7F,0x00,0xC8},
    {"blue",0x00,0x00,0xC8}, {"violet",0x00,0x7F,0xC8},
    {"magenta",0x00,0xFF,0xC8}, {"pink",0x00,0xFF,0x7F},
    {"flesh",0x7F,0xFF,0x3F}, {"bluish-white",0x7F,0x3F,0x7F},
    {"white",0xFF,0xFF,0xFF},
};
static const u8 brightness_levels[] = {0x00,0x2F,0x5F,0x8F,0xBF};

static int send_rgb(u8 r, u8 g, u8 b, int brightness)
{
    u8 buf[4];
    union acpi_object buffer_obj, package_obj, element[1];
    union acpi_object *out;
    u8 scale;

    if (brightness < 0 || brightness > 4) return -EINVAL;
    scale = brightness_levels[brightness];
    buf[0] = (u8)(((u16)g * scale) / 0xBF);
    buf[1] = (u8)(((u16)r * scale) / 0xBF);
    buf[2] = (u8)(((u16)b * scale) / 0xBF);
    buf[3] = 0xF0;

    memset(&buffer_obj, 0, sizeof(buffer_obj));
    buffer_obj.type = ACPI_TYPE_BUFFER;
    buffer_obj.buffer.length = sizeof(buf);
    buffer_obj.buffer.pointer = buf;
    element[0] = buffer_obj;
    memset(&package_obj, 0, sizeof(package_obj));
    package_obj.type = ACPI_TYPE_PACKAGE;
    package_obj.package.count = 1;
    package_obj.package.elements = element;

    out = acpi_evaluate_dsm(dchu_handle, &rgb_guid, 0, 0x67, &package_obj);
    if (!out) {
        pr_err(DRIVER_NAME ": ACPI RGB command failed\n");
        return -EIO;
    }
    ACPI_FREE(out);
    return 0;
}

static const struct kbd_color *find_color(const char *name)
{
    int i;
    for (i=0; i<ARRAY_SIZE(colors); ++i)
        if (!strcmp(name, colors[i].name)) return &colors[i];
    return NULL;
}

static int parse_hex(const char *s, u8 *r, u8 *g, u8 *b)
{
    unsigned int v;
    if (s[0] == '#') s++;
    if (strlen(s) != 6) return -EINVAL;
    if (sscanf(s, "%06x", &v) != 1 || v > 0xFFFFFF) return -EINVAL;
    *r = (v >> 16) & 0xFF;
    *g = (v >> 8) & 0xFF;
    *b = v & 0xFF;
    return 0;
}

static ssize_t kbd_write(struct file *file, const char __user *buf,
                         size_t len, loff_t *off)
{
    char kbuf[64], token[32];
    int brightness=4, n, ret;
    u8 r=0,g=0,b=0;
    const struct kbd_color *c;

    if (!len || len >= sizeof(kbuf)) return -EINVAL;
    if (copy_from_user(kbuf, buf, len)) return -EFAULT;
    kbuf[len]='\0';
    strim(kbuf);
    n = sscanf(kbuf, "%31s %d", token, &brightness);
    if (n < 1 || brightness < 0 || brightness > 4) return -EINVAL;
    if (!strcmp(token, "rgb")) {
        char hex[16];
        if (sscanf(kbuf, "%*s %15s %d", hex, &brightness) < 1) return -EINVAL;
        ret = parse_hex(hex, &r, &g, &b);
        if (ret) return ret;
    } else {
        c = find_color(token);
        if (!c) return -EINVAL;
        r=c->r; g=c->g; b=c->b;
    }
    ret = send_rgb(r,g,b,brightness);
    return ret ? ret : (ssize_t)len;
}

static const struct file_operations fops = { .owner=THIS_MODULE, .write=kbd_write };

static int __init kbd_init(void)
{
    acpi_status status = acpi_get_handle(NULL, "\\_SB.DCHU", &dchu_handle);
    if (ACPI_FAILURE(status)) {
        pr_err(DRIVER_NAME ": \\_SB.DCHU not found; refusing to load\n");
        return -ENODEV;
    }
    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) return major;
    kbd_class = class_create(CLASS_NAME);
    if (IS_ERR(kbd_class)) { unregister_chrdev(major, DEVICE_NAME); return PTR_ERR(kbd_class); }
    if (IS_ERR(device_create(kbd_class, NULL, MKDEV(major,0), NULL, DEVICE_NAME))) {
        class_destroy(kbd_class); unregister_chrdev(major, DEVICE_NAME); return -EINVAL;
    }
    pr_info(DRIVER_NAME ": loaded; CLV0001/DCHU RGB ready\n");
    return 0;
}
static void __exit kbd_exit(void)
{
    device_destroy(kbd_class, MKDEV(major,0)); class_destroy(kbd_class); unregister_chrdev(major, DEVICE_NAME);
}
module_init(kbd_init); module_exit(kbd_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Acer KBD RGB contributors");
MODULE_DESCRIPTION("Acer CLV0001 RGB keyboard controller");
MODULE_VERSION("0.2.1");
