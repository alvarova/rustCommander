from gi.repository import Gio, GLib

bus = Gio.bus_get_sync(Gio.BusType.SESSION, None)
watcher = "org.kde.StatusNotifierWatcher"
path = "/StatusNotifierWatcher"
reply = bus.call_sync(watcher, path, "org.freedesktop.DBus.Properties", "Get",
                      GLib.Variant("(ss)", (watcher, "IsStatusNotifierHostRegistered")),
                      None, Gio.DBusCallFlags.NONE, 2000, None)
if not reply.unpack()[0]:
    raise SystemExit("No hay anfitrión de bandeja")

interface = Gio.DBusNodeInfo.new_for_xml("""
<node><interface name="org.kde.StatusNotifierItem">
<property name="Category" type="s" access="read"/>
<property name="Id" type="s" access="read"/>
<property name="Title" type="s" access="read"/>
<property name="Status" type="s" access="read"/>
<property name="IconName" type="s" access="read"/>
<property name="ItemIsMenu" type="b" access="read"/>
<method name="Activate"><arg type="i" direction="in"/><arg type="i" direction="in"/></method>
<method name="SecondaryActivate"><arg type="i" direction="in"/><arg type="i" direction="in"/></method>
</interface></node>
""").interfaces[0]
loop = GLib.MainLoop()

def activate(connection, sender, object_path, iface, method, args, invocation):
    invocation.return_value(None)
    print("restore", flush=True)
    loop.quit()

def prop(connection, sender, object_path, iface, property_name):
    if property_name == "ItemIsMenu":
        return GLib.Variant("b", False)
    return GLib.Variant("s", {"Category": "ApplicationStatus", "Id": "rustcommander",
                              "Title": "RustCommander", "Status": "Active",
                              "IconName": "system-file-manager"}[property_name])

item = "/StatusNotifierItem"
bus.register_object(item, interface, activate, prop, None)
bus.call_sync(watcher, path, watcher, "RegisterStatusNotifierItem",
              GLib.Variant("(s)", (item,)), None, Gio.DBusCallFlags.NONE, 2000, None)
def owner_changed(connection, sender, object_path, iface, signal, params):
    if not params.unpack()[2]:
        loop.quit()

bus.signal_subscribe("org.freedesktop.DBus", "org.freedesktop.DBus",
                     "NameOwnerChanged", "/org/freedesktop/DBus", watcher,
                     Gio.DBusSignalFlags.NONE, owner_changed)
print("ready", flush=True)
loop.run()
