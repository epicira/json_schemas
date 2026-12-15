#pragma once

inline constexpr const char* C_ConfFileSchema = R"(
{
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
      "tenant_id": {"type": "string", "minLength": 2, "maxLength": 50},
	  "eventlog_level": {"type": "string", "enum" : ["debug", "info", "warn", "err", "critical","trace"], "default": "info"},
	  "eventlog_max_size_mb": {"type": "integer", "minimum": 1, "maximum": 1000, "default": 50},
      "eventlog_max_files": {"type": "integer", "minimum": 1, "maximum": 100, "default": 5},
      "event_subject": {"type": "string", "minLength": 5},
      "gateway_dir": {"type": "string", "minLength": 1, "maxLength": 300},
	  "allow_unknown_sources": {"type": "boolean", "default": false},
      "routing_rules_filename": {"type": "string", "minLength": 5, "maxLength": 200},
      "media_timeout_seconds": {"type": "integer", "minimum": 0, "maximum": 3600, "default": 30},
      "sofia-sip_log_level": {"type": "integer", "minimum": 0, "maximum": 9, "default": 0},
      "profiles": {
        "type": "array",
        "minItems": 1,
        "uniqueItems": true,
        "items": {
            "type": "object",
            "properties": {
                "name": { "type": "string", "minLength": 1 },
                "enable": {"type": "boolean"},
                "proxy_host": { "type": "string", "minLength": 7, "maxLength": 50 },
                "contact_host": { "type": "string", "minLength": 7, "maxLength": 50 },
                "tls_cert_dir": {"type": "string", "minLength": 2, "maxLength": 200},
                "tls_password": {"type": "string", "minLength": 2, "maxLength": 100},
                "proxy_sip_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5060 },
                "proxy_tls_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5061 },
                "enable_reinvite": {"type": "boolean", "default": true },
                "enable_server_rport": {"type": "boolean", "default": true },
                "enable_client_rport": {"type": "boolean", "default": true },
				"media_ip":        { "type": "string", "minLength": 2, "maxLength": 50 },
				"media_public_ip": { "type": "string", "minLength": 2, "maxLength": 50 },
				"rtp_port_min":    { "type": "integer", "minimum": 1024, "maximum": 65534, "default": 16000 },
				"rtp_port_max":    { "type": "integer", "minimum": 1025, "maximum": 65535, "default": 45999 },
				"sip_t1_ms":    {"type": "integer", "minimum": 100,  "maximum": 2000},
				"sip_t2_ms":    {"type": "integer", "minimum": 1000, "maximum": 8000},
				"sip_t4_ms":    {"type": "integer", "minimum": 1000, "maximum": 10000},
				"sip_t1x64_ms": {"type": "integer", "minimum": 2000, "maximum": 64000},
                "enable_sip_logging": {"type": "boolean", "default": false}
            },
            "required": [ "name", "proxy_host", "proxy_sip_port" ]
        }
      }
    },
    "required": [ "tenant_id", "profiles"]
})";

// One file per gateway, e.g. <gateway_dir>/carrier_a.json
inline constexpr const char* C_GatewaySchema = R"(
{
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
        "name":            {"type": "string", "minLength": 1, "maxLength": 64},
        "enable":          {"type": "boolean", "default": true},
        "register":        {"type": "boolean", "default": false},
		"accept_register":      {"type": "boolean", "default": false},
		"register_required": {"type": "boolean", "default": false},
		"register_min_expires": {"type": "integer", "minimum": 30, "maximum": 3600, "default": 60},
		"register_max_expires": {"type": "integer", "minimum": 60, "maximum": 86400, "default": 3600},
        "profile":         {"type": "string", "minLength": 1},
        "proxy":           {"type": "string", "minLength": 3, "maxLength": 255},
		"allowed_sources": {"type": "array","minItems": 1,"uniqueItems": true,
			"items": { "type": "string", "minLength": 2, "maxLength": 50 }
		},
        "outbound_proxy":  {"type": "string", "minLength": 3, "maxLength": 255},
        "transport":       {"type": "string", "enum": ["udp", "tcp", "tls"], "default": "udp"},
        "username":        {"type": "string", "minLength": 1, "maxLength": 128},
        "auth_username":   {"type": "string", "minLength": 1, "maxLength": 128},
        "password":        {"type": "string", "minLength": 1, "maxLength": 128},
        "realm":           {"type": "string", "minLength": 1, "maxLength": 255},
        "from_user":       {"type": "string", "minLength": 1, "maxLength": 128},
        "from_domain":     {"type": "string", "minLength": 1, "maxLength": 255},
        "extension":       {"type": "string", "minLength": 1, "maxLength": 128},
		"ping_seconds":    {"type": "integer", "minimum": 0, "maximum": 3600, "default": 0},
		"ping_fail_threshold": { "type": "integer", "minimum": 1, "maximum": 10, "default": 2 },
        "expire_seconds":  {"type": "integer", "minimum": 60, "maximum": 86400, "default": 3600},
        "retry_seconds":   {"type": "integer", "minimum": 5, "maximum": 3600, "default": 30}
    },
    "required": ["profile", "proxy"],
    "additionalProperties": false,
	"allOf": [
		{
			"if":   { "properties": { "register": { "const": true } }, "required": ["register"] },
			"then": { "required": ["username", "password"] }
		},
		{
			"if":   { "properties": { "accept_register": { "const": true } }, "required": ["accept_register"] },
			"then": { "required": ["username", "password"] }
		}
	],
	"not": {
		"properties": { "register": { "const": true }, "accept_register": { "const": true } },
		"required": ["register", "accept_register"]
	}
})";

// Schema for SIP proxy routing table. Each entry is a JSON object with the following fields:

inline constexpr const char* C_RouteSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
      "routes": 
	{
        "type": "array",
        "minItems": 1,
        "uniqueItems": true,
        "items": {
			"type": "object",
			"properties": {
				"src_gateway": {"type": "string", "minLength": 1, "maxLength": 64},
				"dest_gateway": {"type": "string", "minLength": 1, "maxLength": 64}
			},
			"required": ["src_gateway", "dest_gateway"],
			"additionalProperties": false
			}
		}
	}
})";

inline constexpr const char* C_ReloadRoutesSchema = R"(
{
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
      "event_name": {"type": "string", "const": "request_reload_routes"},
      "event_data": {
        "type": "object"
      }
    },
    "required": ["event_name", "event_data"],
    "additionalProperties": false
})";

inline constexpr const char* C_ReloadGatewaySchema = R"(
{
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
      "event_name": {"type": "string", "const": "request_reload_gateway"},
      "event_data": {
        "type": "object",
        "properties": {
          "gateway_name": {"type": "string", "minLength": 1, "maxLength": 64}
        },
        "required": ["gateway_name"]
      }
    },
    "required": ["event_name", "event_data"],
    "additionalProperties": false
})";

inline constexpr const char* C_ReloadProfileSchema = R"(
{
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "object",
    "properties": {
      "event_name": {"type": "string", "const": "request_reload_profile"},
      "event_data": {
        "type": "object",
        "properties": {
          "profile_name": {"type": "string", "minLength": 1, "maxLength": 64}
        },
        "required": ["profile_name"]
      }
    },
    "required": ["event_name", "event_data"],
    "additionalProperties": false
})";