// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/string.h>
#include "boeffla_wl_blocker.h"

static char list_wl[LENGTH_LIST_WL] = {0};
static char list_wl_default[LENGTH_LIST_WL_DEFAULT] = LIST_WL_DEFAULT;
char list_wl_search[LENGTH_LIST_WL_SEARCH] = {0};
bool wl_blocker_active = false;

static void build_search_string(char *list1, char *list2)
{
	snprintf(list_wl_search, sizeof(list_wl_search), ";%s;%s;", list1, list2);
	wl_blocker_active = (strlen(list1) > 0 || strlen(list2) > 0);
}

static ssize_t wakelock_blocker_show(struct device *dev,
				     struct device_attribute *attr, char *buf)
{
	return snprintf(buf, PAGE_SIZE, "%s\n", list_wl);
}

static ssize_t wakelock_blocker_store(struct device *dev,
				      struct device_attribute *attr,
				      const char *buf, size_t n)
{
	if (n >= LENGTH_LIST_WL)
		return -EINVAL;

	strlcpy(list_wl, buf, sizeof(list_wl));
	strim(list_wl);
	build_search_string(list_wl_default, list_wl);
	return n;
}

static ssize_t wakelock_blocker_default_show(struct device *dev,
					     struct device_attribute *attr,
					     char *buf)
{
	return snprintf(buf, PAGE_SIZE, "%s\n", list_wl_default);
}

static ssize_t wakelock_blocker_default_store(struct device *dev,
					      struct device_attribute *attr,
					      const char *buf, size_t n)
{
	if (n >= LENGTH_LIST_WL_DEFAULT)
		return -EINVAL;

	strlcpy(list_wl_default, buf, sizeof(list_wl_default));
	strim(list_wl_default);
	build_search_string(list_wl_default, list_wl);
	return n;
}

static ssize_t version_show(struct device *dev,
			    struct device_attribute *attr, char *buf)
{
	return snprintf(buf, PAGE_SIZE, "%s\n", BOEFFLA_WL_BLOCKER_VERSION);
}

static DEVICE_ATTR(wakelock_blocker, 0644,
		   wakelock_blocker_show, wakelock_blocker_store);
static DEVICE_ATTR(wakelock_blocker_default, 0644,
		   wakelock_blocker_default_show, wakelock_blocker_default_store);
static DEVICE_ATTR(version, 0444, version_show, NULL);

static struct attribute *boeffla_wl_blocker_attrs[] = {
	&dev_attr_wakelock_blocker.attr,
	&dev_attr_wakelock_blocker_default.attr,
	&dev_attr_version.attr,
	NULL,
};

static struct attribute_group boeffla_wl_blocker_group = {
	.attrs = boeffla_wl_blocker_attrs,
};

static struct miscdevice boeffla_wl_blocker_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "boeffla_wakelock_blocker",
};

static int __init boeffla_wl_blocker_init(void)
{
	int ret;

	ret = misc_register(&boeffla_wl_blocker_device);
	if (ret)
		return ret;

	ret = sysfs_create_group(&boeffla_wl_blocker_device.this_device->kobj,
				 &boeffla_wl_blocker_group);
	if (ret) {
		misc_deregister(&boeffla_wl_blocker_device);
		return ret;
	}

	build_search_string(list_wl_default, list_wl);
	return 0;
}
late_initcall(boeffla_wl_blocker_init);
