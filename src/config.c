#include <assert.h>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>

#include <net/if.h>
#include <netinet/in.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


#include "config.h"
#include "log.h"

#ifndef LUA_CONFIG_TOPLEVEL_TABLE_NAME
#define LUA_CONFIG_TOPLEVEL_TABLE_NAME "drp"
#endif

// Accessed via [drp_config_get]
static _Atomic(drp_config *) const globalConfig = &(drp_config){
  .state = nullptr,
};

_Atomic(drp_config *) drp_config_get(void) {
  return globalConfig;
}

in_addr_t *drp_config_get_server_ipv4(_Atomic(drp_config *) const config) {
  if (!atomic_flag_test_and_set(&config->ipv4Enable)) {
    atomic_flag_clear(&config->ipv4Enable);
    return nullptr;
  }

  return &config->ipv4Addr;
}

struct in6_addr_t *drp_config_get_server_ipv6(_Atomic(drp_config *) const config) {
  if (!atomic_flag_test_and_set(&config->ipv6Enable)) {
    atomic_flag_clear(&config->ipv6Enable);
    return nullptr;
  }

  return config->ipv6Addr;
}

// TODO: Handle IPv6 and non-UDP DNS requests
// Assumes [handler->ip] is allocated.
// Return NULL on error.
const drp_dns_handler *drp_config_lua_get_handler(const _Atomic(drp_config *) config, drp_dns_handler *const handler, const char *domain) {
  bool lock = atomic_flag_test_and_set(&config->lock);

  // Spinlock
  while (lock) {
    usleep(100);
    lock = atomic_flag_test_and_set(&config->lock);
  }

  lua_State *L = config->state;

  lua_getglobal(L, "drp");
  lua_getfield(L, -1, "handler");

  if (!lua_isfunction(L, -1)) {
    LOG_ERROR("drp.handler is not a function\n");
    return nullptr;
  }
  
  lua_pushstring(L, domain);
  if (lua_pcall(L, 1, 1, 0) != LUA_OK) {
    LOG_ERROR("Error in calling a handler: %s\n", lua_tostring(L, -1));
    return nullptr;
  }

  if (!lua_istable(L, -1)) {
    LOG_ERROR("drp.handler returned a non-table");
    return nullptr;
  }
  lua_getfield(L, -1, "port");
  if (lua_isinteger(L, -1)) {
    handler->port = lua_tointeger(L, -1);
    lua_pop(L, 1);
  }

  const char *strPtr = nullptr;

  lua_getfield(L, -1, "ifname");
  if (lua_isstring(L, -1)) {
    strPtr = lua_tostring(L, -1);
    strncpy(handler->ifname, strPtr, sizeof(handler->ifname));
  }
  lua_pop(L, 1);

  lua_getfield(L, -1, "ipv4");
  if (lua_isstring(L, -1)) {
    strPtr = lua_tostring(L, -1);
    strncpy(handler->ip, strPtr, IP_ADDRESS_STR_LENGTH);
    handler->ip[IP_ADDRESS_STR_LENGTH] = '\0';
  }
  lua_pop(L, 1);
  
  atomic_flag_clear(&config->lock);

  return handler;
}


enum ConfigReloadResult drp_config_reload(const _Atomic(drp_config *) config, const char *configPath) {
  bool locked = atomic_flag_test_and_set(&config->lock);
  if (locked) {
    return CRR_RESULT_LOCKED;
  }

  lua_State *const L = config->state;
  LOG_PRINT("Reloading Lua config\n");
  if (luaL_dofile(L, configPath) != LUA_OK) {
    LOG_ERROR("Failed to load lua config: %s\n", lua_tostring(L, -1));
    lua_close(L);
    return CRR_RESULT_ERR;
  }

  atomic_flag_clear(&config->lock);
  return CRR_RESULT_OK;
}

int drp_config_load(const char *filename) {
  LOG_PRINT("Creating new Lua state\n");
  lua_State *const L = luaL_newstate();
  luaL_openlibs(L);
  //luaopen_math(L);
  //luaopen_io(L);
  
  
  lua_newtable(L);
  lua_setglobal(L, "drp");

  LOG_PRINT("Loading Lua config\n");
  if (luaL_dofile(L, filename) != LUA_OK) {
    LOG_ERROR("Failed to load lua config: %s\n", lua_tostring(L, -1));
    lua_close(L);
    return -1;
  }

  lua_pop(L, lua_gettop(L));
  LOG_PRINT("Loaded lua config\n");

  globalConfig->state = L;
  return 0;
}
