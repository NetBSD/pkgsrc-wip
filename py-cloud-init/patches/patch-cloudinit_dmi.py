$NetBSD$

--- cloudinit/dmi.py.orig	2026-07-27 14:56:24.000000000 +0000
+++ cloudinit/dmi.py
@@ -9,6 +9,7 @@ from cloudinit.util import (
     is_container,
     is_DragonFlyBSD,
     is_FreeBSD,
+    is_NetBSD,
     is_OpenBSD,
 )
 
@@ -22,6 +23,7 @@ class KernelNames(NamedTuple):
     linux: str
     freebsd: Optional[str]
     openbsd: Optional[str]
+    netbsd: Optional[str]
 
 
 # FreeBSD's kenv(1) and Linux /sys/class/dmi/id/* both use different names from
@@ -31,51 +33,58 @@ class KernelNames(NamedTuple):
 # These tools offer a "cheaper" way to access those values over dmidecode.
 # This is our canonical translation table. If we add more tools on other
 # platforms to find dmidecode's values, their keys need to be put in here.
+MD = "machdep.dmi."
 DMIDECODE_TO_KERNEL = {
     "baseboard-asset-tag": KernelNames(
-        "board_asset_tag", "smbios.planar.tag", None
+        "board_asset_tag", "smbios.planar.tag", None, MD+"board-asset-tag"
     ),
     "baseboard-manufacturer": KernelNames(
-        "board_vendor", "smbios.planar.maker", None
+        "board_vendor", "smbios.planar.maker", None, MD+"board-vendor"
     ),
     "baseboard-product-name": KernelNames(
-        "board_name", "smbios.planar.product", None
+        "board_name", "smbios.planar.product", None, MD+"board-product"
     ),
     "baseboard-serial-number": KernelNames(
-        "board_serial", "smbios.planar.serial", None
+        "board_serial", "smbios.planar.serial", None, MD+"board-serial"
     ),
     "baseboard-version": KernelNames(
-        "board_version", "smbios.planar.version", None
+        "board_version", "smbios.planar.version", None, MD+"board-version"
     ),
-    "bios-release-date": KernelNames("bios_date", "smbios.bios.reldate", None),
-    "bios-vendor": KernelNames("bios_vendor", "smbios.bios.vendor", None),
-    "bios-version": KernelNames("bios_version", "smbios.bios.version", None),
+    "bios-release-date": KernelNames(
+        "bios_date", "smbios.bios.reldate", None, MD+"bios-date"
+    ),
+    "bios-vendor": KernelNames(
+        "bios_vendor", "smbios.bios.vendor", None, MD+"bios-vendor"
+    ),
+    "bios-version": KernelNames(
+        "bios_version", "smbios.bios.version", None, MD+"bios-version"
+    ),
     "chassis-asset-tag": KernelNames(
-        "chassis_asset_tag", "smbios.chassis.tag", None
+        "chassis_asset_tag", "smbios.chassis.tag", None, MD+"chassis-asset-tag"
     ),
     "chassis-manufacturer": KernelNames(
-        "chassis_vendor", "smbios.chassis.maker", "hw.vendor"
+        "chassis_vendor", "smbios.chassis.maker", "hw.vendor", MD+"chassis-vendor"
     ),
     "chassis-serial-number": KernelNames(
-        "chassis_serial", "smbios.chassis.serial", "hw.uuid"
+        "chassis_serial", "smbios.chassis.serial", "hw.uuid", MD+"chassis-serial"
     ),
     "chassis-version": KernelNames(
-        "chassis_version", "smbios.chassis.version", None
+        "chassis_version", "smbios.chassis.version", None, MD+"chassis-version"
     ),
     "system-manufacturer": KernelNames(
-        "sys_vendor", "smbios.system.maker", "hw.vendor"
+        "sys_vendor", "smbios.system.maker", "hw.vendor", MD+"system-vendor"
     ),
     "system-product-name": KernelNames(
-        "product_name", "smbios.system.product", "hw.product"
+        "product_name", "smbios.system.product", "hw.product", MD+"system-product"
     ),
     "system-serial-number": KernelNames(
-        "product_serial", "smbios.system.serial", "hw.uuid"
+        "product_serial", "smbios.system.serial", "hw.uuid", MD+"system-serial"
     ),
     "system-uuid": KernelNames(
-        "product_uuid", "smbios.system.uuid", "hw.uuid"
+        "product_uuid", "smbios.system.uuid", "hw.uuid", MD+"system-uuid"
     ),
     "system-version": KernelNames(
-        "product_version", "smbios.system.version", None
+        "product_version", "smbios.system.version", None, MD+"system-version"
     ),
 }
 
@@ -143,18 +152,15 @@ def _read_sysctl(key: str) -> Optional[str]:
 
 def _read_sysctl(key: str) -> Optional[str]:
     """
-    Reads dmi data from OpenBSD's sysctl(8)
+    Reads dmi data from sysctl(8)
     """
-    kmap = DMIDECODE_TO_KERNEL.get(key)
-    if kmap is None or kmap.openbsd is None:
-        return None
 
-    LOG.debug("querying dmi data %s", kmap.openbsd)
+    LOG.debug("querying dmi data %s", key)
 
     try:
-        cmd = ["sysctl", "-qn", kmap.openbsd]
+        cmd = ["sysctl", "-n", key]
         result = subp.subp(cmd).stdout.strip()
-        LOG.debug("sysctl returned '%s' for '%s'", result, kmap.openbsd)
+        LOG.debug("sysctl returned '%s' for '%s'", result, key)
         return result
     except subp.ProcessExecutionError as e:
         LOG.debug("failed sysctl cmd: %s\n%s", cmd, e)
@@ -203,7 +209,16 @@ def read_dmi_data(key: str) -> Optional[str]:
     if is_FreeBSD() or is_DragonFlyBSD():
         return _read_kenv(key)
 
-    if is_OpenBSD():
+    if is_OpenBSD() or is_NetBSD():
+        kmap = DMIDECODE_TO_KERNEL.get(key)
+        if kmap is None:
+            return None
+        if is_OpenBSD() :
+            key = kmap.openbsd
+        if is_NetBSD():
+            key = kmap.netbsd
+        if key is None:
+            return None
         return _read_sysctl(key)
 
     syspath_value = _read_dmi_syspath(key)
