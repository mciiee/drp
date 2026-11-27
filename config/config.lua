print('[config] loading config...')

local default_handler = {
  ifname = "lo",
  port = 53,
  ipv4 = "127.0.0.1"
}

local local_handler = {
  ifname = "wlp1s0",
  port = 53,
  ipv4 = "10.1.1.51"
}

local nu_pattern = '.*nu%.edu%.kz$'

-- @tparam string domain
-- @return a handler
local function handle_request_domain(domain)
  local match = string.match(domain, nu_pattern, 1)
  if match == nil then
    return default_handler
  end
  return local_handler
end


drp.handler = handle_request_domain

