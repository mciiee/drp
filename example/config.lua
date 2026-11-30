-- Example config

local default_handler = {
  ifname = "lo",
  port = 53,
  ipv4 = "127.0.0.1"
}

local local_handler = {
  ifname = "wlp1s0",
  port = 53,
  ipv4 = "192.168.1.1"
}

local example_pattern = '.*%.edu%.kz$'

-- @tparam string domain
-- @return a handler
local function handle_request_domain(domain)
  local match = string.match(domain, example_pattern, 1)
  if match == nil then
    return default_handler
  end
  return local_handler
end


drp.handler = handle_request_domain

