# drp
Lua-scriptable DNS reverse proxy

Currently only supports DNS over UDP(IPv4), support for TCP and IPv6 is still WIP.

## Building
Prerequisites:
- GNU make
- C23 compiler (clang is used by default)
- pkg-config
- liblua

As a typical GNU Make project - assuming that your compiler is `/bin/cc` - run:

`make CC=/bin/cc`

Then, run from the root directory:

`./build/drp`

## Config

Scripting is done in Lua. An example config is in `example/config.lua`

Config docs is WIP.
