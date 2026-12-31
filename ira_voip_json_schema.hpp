#pragma once

inline constexpr const char* C_ConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "tenant_id": false,
	  "cluster": false,
	  "config_mode": {"type": "string", "enum": ["local", "central"], "default": "local"},
	  "node_id": {"type": "string", "minLength": 1, "maxLength": 128},
	  "role": {"type": "string", "minLength": 1, "maxLength": 64},
	  "allow_cached_fallback": {"type": "boolean", "default": true},
	  "central_fetch_timeout_seconds": {"type": "integer", "minimum": 1, "maximum": 120, "default": 15},
	  "central_retry_interval_seconds": {"type": "integer", "minimum": 1, "maximum": 300, "default": 5},
	  "tenants_dir": {"type": "string", "minLength": 1, "maxLength": 300},
	  "eventlog_level": {"type": "string", "enum" : ["debug", "info", "warn", "err", "critical","trace","off"], "default": "off"},
	  "eventlog_max_size_mb": {"type": "integer", "minimum": 1, "maximum": 1000, "default": 50},
	  "eventlog_max_files": {"type": "integer", "minimum": 1, "maximum": 100, "default": 5},
	  "event_subject": {"type": "string", "minLength": 5},
	  "gateway_dir": {"type": "string", "minLength": 1, "maxLength": 300},
	  "recording_dir": {"type": "string", "minLength": 1, "maxLength": 300},
	  "allow_unknown_sources": {"type": "boolean", "default": false},
	  "routing_rules_filename": {"type": "string", "minLength": 5, "maxLength": 200},
	  "media_timeout_seconds": {"type": "integer", "minimum": 0, "maximum": 3600, "default": 30},
	  "media_threads": {"type": "integer", "minimum": 0, "default": 0, "description": "Number of media I/O threads, 0 = auto-detect based on CPU cores"},
	  "ocs": {
		"type": "object",
		"properties": {
			"enable": { "type": "boolean", "default": false },
			"mode": { "type": "string", "enum": ["authorize", "cdr_only", "none"], "default": "authorize" },
			"url": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://", "format": "uri" },
			"local_bind_ip": { "type": "string", "minLength": 2, "maxLength": 64 },
			"tenant": { "type": "string", "minLength": 1, "maxLength": 128 },
			"category": { "type": "string", "minLength": 1, "maxLength": 64, "default": "call" },
			"request_type": { "type": "string", "enum": ["*prepaid", "*postpaid", "*pseudoprepaid", "*rated", "*none"], "default": "*prepaid" },
			"timeout_ms": { "type": "integer", "minimum": 100, "maximum": 30000, "default": 1500 },
			"debit_interval_seconds": { "type": "integer", "minimum": 1, "maximum": 3600, "default": 30 },
			"min_usage_seconds": { "type": "integer", "minimum": 0, "maximum": 3600, "default": 1 },
			"fail_open": { "type": "boolean", "default": false },
			"process_cdr": { "type": "boolean", "default": true },
			"cdr_include_rejected": { "type": "boolean", "default": false },
			"get_routes": { "type": "boolean", "default": false },
			"authorize_all_calls": { "type": "boolean", "default": false },
			"reject_code": { "type": "integer", "minimum": 400, "maximum": 699, "default": 402 },
			"retry_attempts": { "type": "integer", "minimum": 0, "maximum": 5, "default": 2 },
			"retry_backoff_ms": { "type": "integer", "minimum": 50, "maximum": 10000, "default": 500 },
			"circuit_breaker_threshold": { "type": "integer", "minimum": 0, "maximum": 100, "default": 5 },
			"circuit_breaker_cooldown_seconds": { "type": "integer", "minimum": 1, "maximum": 300, "default": 15 },
			"shutdown_flush_timeout_ms": { "type": "integer", "minimum": 0, "maximum": 60000, "default": 5000 },
			"send_idempotency_header": { "type": "boolean", "default": true },
			"cdr_spool": {
				"type": "object",
				"properties": {
					"jetstream_enable": { "type": "boolean", "default": true },
					"stream_name": { "type": "string", "minLength": 1, "maxLength": 128, "default": "IRA_CDR" },
					"subject": { "type": "string", "minLength": 1, "maxLength": 128, "default": "ira.cdr" },
					"durable_name": { "type": "string", "minLength": 1, "maxLength": 128, "default": "ira_ocs_cdr_replay" },
					"replicas": { "type": "integer", "minimum": 1, "maximum": 5, "default": 1 },
					"max_age_hours": { "type": "integer", "minimum": 1, "maximum": 8760, "default": 168 },
					"max_bytes_mb": { "type": "integer", "minimum": 1, "maximum": 1048576, "default": 1024 },
					"max_deliver": { "type": "integer", "minimum": 1, "maximum": 1000, "default": 20 },
					"ack_wait_seconds": { "type": "integer", "minimum": 5, "maximum": 3600, "default": 30 },
					"replay_interval_seconds": { "type": "integer", "minimum": 1, "maximum": 3600, "default": 15 },
					"replay_batch_size": { "type": "integer", "minimum": 1, "maximum": 1000, "default": 50 },
					"publish_all_to_jetstream": { "type": "boolean", "default": false },
					"fallback_dir": { "type": "string", "maxLength": 300 },
					"fallback_max_files": { "type": "integer", "minimum": 1, "maximum": 1000000, "default": 100000 }
				},
				"additionalProperties": false
			},
			"extra_headers": {
				"type": "object",
				"propertyNames": { "minLength": 1, "maxLength": 128 },
				"additionalProperties": { "type": "string", "maxLength": 1024 }
			},
			"allowed_callback_cidrs": {
				"type": "array",
				"uniqueItems": true,
				"items": { "type": "string", "minLength": 2, "maxLength": 64 }
			},
			"tls": {
				"type": "object",
				"properties": {
					"verify_peer": { "type": "boolean", "default": true },
					"verify_hostname": { "type": "boolean", "default": true },
					"ca_cert_file": { "type": "string", "minLength": 1, "maxLength": 300 },
					"client_cert_file": { "type": "string", "minLength": 1, "maxLength": 300 },
					"client_key_file": { "type": "string", "minLength": 1, "maxLength": 300 },
					"client_key_passphrase_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"client_key_passphrase": { "type": "string", "maxLength": 256 },
					"min_tls_version": { "type": "string", "enum": ["1.2", "1.3"], "default": "1.2" }
				},
				"dependencies": {
					"client_cert_file": ["client_key_file"],
					"client_key_file": ["client_cert_file"]
				},
				"additionalProperties": false
			},
			"auth": {
				"type": "object",
				"properties": {
					"type": { "type": "string", "enum": ["none", "bearer_static", "oauth2_client_credentials", "jwt_bearer"], "default": "none" },
					"token": { "type": "string", "minLength": 1, "maxLength": 4096 },
					"token_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"token_url": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://", "format": "uri" },
					"client_id": { "type": "string", "minLength": 1, "maxLength": 256 },
					"client_secret": { "type": "string", "minLength": 1, "maxLength": 512 },
					"client_secret_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"scope": { "type": "string", "maxLength": 512 },
					"audience": { "type": "string", "maxLength": 512 },
					"refresh_margin_seconds": { "type": "integer", "minimum": 1, "maximum": 600, "default": 30 },
					"jwt_issuer": { "type": "string", "minLength": 1, "maxLength": 256 },
					"jwt_subject": { "type": "string", "minLength": 1, "maxLength": 256 },
					"jwt_audience": { "type": "string", "minLength": 1, "maxLength": 512 },
					"jwt_key_id": { "type": "string", "minLength": 1, "maxLength": 128 },
					"jwt_algorithm": { "type": "string", "enum": ["RS256", "ES256"], "default": "RS256" },
					"jwt_private_key_file": { "type": "string", "minLength": 1, "maxLength": 300 },
					"jwt_private_key_passphrase_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"jwt_private_key_passphrase": { "type": "string", "maxLength": 256 },
					"jwt_ttl_seconds": { "type": "integer", "minimum": 30, "maximum": 3600, "default": 300 }
				},
				"allOf": [
					{
						"if": { "properties": { "type": { "const": "bearer_static" } }, "required": ["type"] },
						"then": { "anyOf": [ { "required": ["token"] }, { "required": ["token_env"] } ] }
					},
					{
						"if": { "properties": { "type": { "const": "oauth2_client_credentials" } }, "required": ["type"] },
						"then": { "required": ["token_url", "client_id"] }
					},
					{
						"if": { "properties": { "type": { "const": "jwt_bearer" } }, "required": ["type"] },
						"then": { "required": ["jwt_private_key_file"] }
					}
				],
				"additionalProperties": false
			}
		},
		"additionalProperties": false,
		"if": {
			"properties": {
				"enable": { "const": true },
				"mode": { "const": "authorize" }
			},
			"required": ["enable"]
		},
		"then": {
			"required": ["url"]
		}
	  },
	  "profiles": {
		"type": "array",
		"minItems": 1,
		"uniqueItems": true,
		"items": {
			"type": "object",
			"properties": {
				"name": { "type": "string", "minLength": 1 },
				"enable": {"type": "boolean"},
				"max_channels": {"type": "integer", "minimum": 10, "maximum": 25000, "default": 5000, "description": "One proxy session will need two channels per call, but one channel for endpoint"},
				"proxy_host": { "type": "string", "minLength": 7, "maxLength": 50 },
				"contact_host": { "type": "string", "minLength": 7, "maxLength": 50 },
				"tls_cert_dir": {"type": "string", "minLength": 2, "maxLength": 200},
				"tls_password": {"type": "string", "minLength": 2, "maxLength": 100},
				"proxy_sip_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5060 },
				"proxy_tls_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5061 },
				"proxy_ws_port":  {"type": "integer", "minimum": 0, "maximum": 65535, "default": 0, "description": "SIP over WebSocket (ws) listener port for WebRTC phones; 0 = disabled" },
				"proxy_wss_port": {"type": "integer", "minimum": 0, "maximum": 65535, "default": 0, "description": "SIP over secure WebSocket (wss) listener port for WebRTC phones (requires tls_cert_dir); 0 = disabled" },
				"enable_reinvite": {"type": "boolean", "default": true },
				"media_ip":        { "type": "string", "minLength": 2, "maxLength": 50 },
				"media_public_ip": { "type": "string", "minLength": 2, "maxLength": 50 },
				"rtp_port_min":    { "type": "integer", "minimum": 1024, "maximum": 65534, "default": 16000 },
				"rtp_port_max":    { "type": "integer", "minimum": 1025, "maximum": 65535, "default": 45999 },
				"sip_shards":   {"type": "integer", "minimum": 0, "maximum": 64, "default": 0, "description": "Number of libre SIP worker shards, 0 = auto"},
				"enable_sip_logging": {"type": "boolean", "default": false},
				"phone_registration": {
					"type": "object",
					"properties": {
						"enable": { "type": "boolean", "default": false },
						"auth_calls": { "type": "boolean", "default": true },
						"min_expires": { "type": "integer", "minimum": 30, "maximum": 3600, "default": 60 },
						"max_expires": { "type": "integer", "minimum": 60, "maximum": 86400, "default": 3600 },
						"allow_cidrs": {
							"type": "array",
							"uniqueItems": true,
							"items": { "type": "string", "minLength": 2, "maxLength": 50 }
						},
						"deny_cidrs": {
							"type": "array",
							"uniqueItems": true,
							"items": { "type": "string", "minLength": 2, "maxLength": 50 }
						}
					},
					"additionalProperties": false
				}
			},
			"required": [ "name", "proxy_host", "proxy_sip_port" ],
			"not": {
				"anyOf": [
					{ "required": [ "cndr" ] },
					{ "required": [ "sip_cid_type" ] },
					{ "required": [ "cid_type" ] },
					{ "required": [ "cid-type" ] }
				]
			},
			"if": {
				"properties": { "proxy_wss_port": { "minimum": 1 } },
				"required": [ "proxy_wss_port" ]
			},
			"then": {
				"required": [ "tls_cert_dir" ]
			}
		}
	  }
	},
	"if": {
		"properties": { "config_mode": { "const": "central" } },
		"required": [ "config_mode" ]
	},
	"then": {},
	"else": {
		"required": [ "profiles" ]
	}
})";

inline constexpr const char* C_ProfileExample = R"(
{
  "name": "internal",
  "proxy_host": "10.0.0.10",
  "proxy_sip_port": 5060,
  "phone_registration": {
	"enable": true,
	"auth_calls": true,
	"min_expires": 60,
	"max_expires": 3600,
	"allow_cidrs": ["10.0.0.0/8", "192.168.0.0/16"],
	"deny_cidrs": ["192.168.100.0/24"]
  }
}
)";

// One file per gateway, e.g. <gateway_dir>/carrier_a.json
inline constexpr const char* C_GatewaySchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"name":            {"type": "string", "minLength": 1, "maxLength": 64},
		"enable":          {"type": "boolean", "default": true},
		"tenant_id":       {"type": "string", "minLength": 2, "maxLength": 50},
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
		"require_siprec_cap": { "type": "boolean", "default": false },
		"cndr": {
			"type": "object",
			"properties": {
				"inbound_restrict": { "type": "boolean", "default": false },
				"outbound_restrict": { "type": "boolean", "default": false },
				"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"], "default": "none" },
				"trust_pai": { "type": "boolean", "default": false }
			},
			"additionalProperties": false
		},
		"expire_seconds":  {"type": "integer", "minimum": 60, "maximum": 86400, "default": 3600},
		"retry_seconds":   {"type": "integer", "minimum": 5, "maximum": 3600, "default": 30}
	},
	"required": ["profile", "proxy"],
	"additionalProperties": false,
	"allOf": [
		{
			"if": { "properties": { "register": { "const": true } }, "required": ["register"] },
			"then": {
				"required": ["username", "password"],
				"properties": { "accept_register": { "const": false } }
			}
		},
		{
			"if": { "properties": { "accept_register": { "const": true } }, "required": ["accept_register"] },
			"then": {
				"required": ["username", "password"]
			}
		}
	]
})";

// Stage 1 main dialplan schema: used ONLY when tenant_id is not yet known (e.g. shared inbound gateways).
// Matches destination, caller, source gateway(s), and SIP headers to assign tenant_id or reject early.
inline constexpr const char* C_MainDialPlanSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"profiles": {
			"type": "object",
			"minProperties": 1,
			"propertyNames": { "minLength": 1, "maxLength": 64 },
			"additionalProperties": {
				"type": "array",
				"minItems": 1,
				"items": {
					"type": "object",
					"properties": {
						"name": { "type": "string", "minLength": 1 },
						"enabled": { "type": "boolean", "default": true },
						"direction": { "const": "inbound", "default": "inbound" },
						"match": {
							"type": "object",
							"properties": {
								"destination": { "type": "string", "minLength": 1, "format": "regex" },
								"caller": { "type": "string", "minLength": 1, "format": "regex" },
								"gateway": { "type": "string", "minLength": 1, "maxLength": 64 },
								"gateways": {
									"type": "array",
									"minItems": 1,
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 1, "maxLength": 64 }
								},
								"headers": {
									"type": "object",
									"minProperties": 1,
									"propertyNames": { "minLength": 1, "maxLength": 128 },
									"additionalProperties": { "type": "string", "minLength": 1, "format": "regex" }
								}
							},
							"minProperties": 1,
							"additionalProperties": false
						},
						"actions": {
							"type": "array",
							"minItems": 1,
							"maxItems": 1,
							"items": {
								"type": "object",
								"required": ["type"],
								"properties": {
									"type": { "type": "string", "enum": ["set_tenant", "reject"] }
								},
								"if": { "properties": { "type": { "const": "set_tenant" } } },
								"then": {
									"properties": {
										"type": { "const": "set_tenant" },
										"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 }
									},
									"required": ["tenant_id"],
									"additionalProperties": false
								},
								"else": {
									"properties": {
										"type": { "const": "reject" },
										"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 }
									},
									"additionalProperties": false
								}
							}
						}
					},
					"required": ["name", "match", "actions"],
					"additionalProperties": false
				}
			}
		}
	},
	"required": ["profiles"],
	"additionalProperties": false
})";

inline constexpr const char* C_MainDialPlanExample = R"(
{
	"profiles": {
		"external": [
			{
				"name": "did_to_acme",
				"enabled": true,
				"match": {
					"gateways": ["carrier_a"],
					"destination": "^1800555\\d{4}$"
				},
				"actions": [
					{ "type": "set_tenant", "tenant_id": "acme" }
				]
			},
			{
				"name": "header_to_beta",
				"enabled": true,
				"match": {
					"headers": { "X-Customer-Code": "^BETA-" }
				},
				"actions": [
					{ "type": "set_tenant", "tenant_id": "beta" }
				]
			},
			{
				"name": "block_premium_numbers",
				"enabled": true,
				"match": {
					"destination": "^900\\d+$"
				},
				"actions": [
					{ "type": "reject", "code": 403 }
				]
			}
		]
	}
})";

// Stage 2 per-tenant full dialplan schema (all actions including route; no match.tenant or set_tenant)
inline constexpr const char* C_DialPlanSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"profiles": {
			"type": "object",
			"minProperties": 1,
			"propertyNames": { "minLength": 1, "maxLength": 64 },
			"additionalProperties": {
				"type": "array",
				"minItems": 1,
				"items": {
					"type": "object",
					"properties": {
						"name": { "type": "string", "minLength": 1 },
						"enabled": { "type": "boolean", "default": true },
						"direction": { "type": "string", "enum": ["inbound", "outbound"], "default": "inbound" },
						"call_scope": { "type": "string", "enum": ["local", "domestic", "international"] },
						"match": {
							"type": "object",
							"properties": {
								"destination": { "type": "string", "minLength": 1, "format": "regex" },
								"destination_list": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
								"caller": { "type": "string", "minLength": 1, "format": "regex" },
								"caller_list": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
								"gateway": { "type": "string", "minLength": 1, "maxLength": 64 },
								"gateways": {
									"type": "array",
									"minItems": 1,
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 1, "maxLength": 64 }
								},
								"headers": {
									"type": "object",
									"minProperties": 1,
									"propertyNames": { "minLength": 1, "maxLength": 128 },
									"additionalProperties": { "type": "string", "minLength": 1, "format": "regex" }
								}
							},
							"minProperties": 1,
							"allOf": [
								{ "not": { "required": ["destination", "destination_list"] } },
								{ "not": { "required": ["caller", "caller_list"] } }
							],
							"additionalProperties": false
						},
						"actions": {
							"type": "array",
							"minItems": 1,
							"items": {
								"type": "object",
								"required": ["type"],
								"properties": {
									"type": {
										"type": "string",
										"enum": ["route", "ringing", "answer", "sleep", "play", "reject", "hangup", "siprec", "event", "set_call_param", "record", "ocs", "cndr"]
									}
								},
								"allOf": [
									{
										"if": { "properties": { "type": { "const": "route" } } },
										"then": {
											"required": ["target"],
											"properties": {
												"target": { "type": "string", "enum": ["gateway", "extension"] }
											},
											"if": { "properties": { "target": { "const": "gateway" } } },
											"then": {
												"properties": {
													"type": { "const": "route" },
													"target": { "const": "gateway" },
													"gateways": {
														"type": "array",
														"minItems": 1,
														"items": { "type": "string", "minLength": 1 }
													}
												},
												"required": ["gateways"],
												"additionalProperties": false
											},
											"else": {
												"properties": {
													"type": { "const": "route" },
													"target": { "const": "extension" },
													"profile": { "type": "string", "minLength": 1 }
												},
												"additionalProperties": false
											}
										}
									},
									{
										"if": { "properties": { "type": { "const": "ringing" } } },
										"then": {
											"properties": {
												"type": { "const": "ringing" }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "answer" } } },
										"then": {
											"properties": {
												"type": { "const": "answer" },
												"connect_ratio": { "type": "integer", "minimum": 0, "maximum": 100, "default": 100 }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "sleep" } } },
										"then": {
											"properties": {
												"type": { "const": "sleep" },
												"duration_ms": { "type": "integer", "minimum": 0, "maximum": 600000 }
											},
											"required": ["duration_ms"],
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "play" } } },
										"then": {
											"properties": {
												"type": { "const": "play" },
												"file": { "type": "string", "minLength": 1 },
												"duration_seconds": { "type": "integer", "minimum": 1 }
											},
											"required": ["file", "duration_seconds"],
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "reject" } } },
										"then": {
											"properties": {
												"type": { "const": "reject" },
												"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "hangup" } } },
										"then": {
											"properties": {
												"type": { "const": "hangup" },
												"code": { "type": "integer", "minimum": 200, "maximum": 699, "default": 200 }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "siprec" } } },
										"then": {
											"properties": {
												"type": { "const": "siprec" },
												"gateways": {
													"type": "array",
													"minItems": 1,
													"items": { "type": "string", "minLength": 1 }
												},
												"stream_leg": { "type": "string", "enum": ["both", "aleg", "bleg"], "default": "both" },
												"trigger": { "type": "string", "enum": ["answered", "early"], "default": "answered" }
											},
											"required": ["gateways"],
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "event" } } },
										"then": {
											"properties": {
												"type": { "const": "event" },
												"events": {
													"type": "array",
													"uniqueItems": true,
													"items": {
														"type": "string",
														"enum": ["dialing", "bridging", "ringing", "answered", "hangup"]
													}
												},
												"event_subject": { "type": "string", "minLength": 2 },
												"sip_headers": {
													"type": "array",
													"minItems": 1,
													"items": {
														"type": "object",
														"properties": {
															"event_name": {
																"type": "string",
																"enum": ["dialing", "bridging", "ringing", "answered", "hangup"]
															},
															"sip_header": { "type": "string", "minLength": 1, "maxLength": 128 },
															"var_name": { "type": "string", "minLength": 1, "maxLength": 128 }
														},
														"required": ["event_name", "sip_header", "var_name"],
														"additionalProperties": false
													}
												}
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "set_call_param" } } },
										"then": {
											"properties": {
												"type": { "const": "set_call_param" },
												"params": { "type": "object" }
											},
											"required": ["params"],
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "record" } } },
										"then": {
											"properties": {
												"type": { "const": "record" },
												"format": {
													"type": "string",
													"enum": ["pcm_wav", "wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"],
													"default": "pcm_wav"
												},
												"flac_level": { "type": "integer", "minimum": 0, "maximum": 8, "default": 5 },
												"mp3_quality": { "type": "integer", "minimum": 0, "maximum": 9, "default": 5 },
												"mp3_bitrate": { "type": "integer", "minimum": 16, "maximum": 320, "default": 64 },
												"trigger": { "type": "string", "enum": ["answered", "early"], "default": "answered" }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "ocs" } } },
										"then": {
											"properties": {
												"type": { "const": "ocs" },
												"enable": { "type": "boolean", "default": true },
												"mode": { "type": "string", "enum": ["authorize", "cdr_only", "none"] },
												"request_type": { "type": "string", "enum": ["*prepaid", "*postpaid", "*pseudoprepaid", "*rated", "*none"] },
												"tenant": { "type": "string", "minLength": 1, "maxLength": 128 },
												"category": { "type": "string", "minLength": 1, "maxLength": 64 },
												"account": { "type": "string", "minLength": 1, "maxLength": 128 },
												"subject": { "type": "string", "minLength": 1, "maxLength": 128 },
												"debit_interval_seconds": { "type": "integer", "minimum": 1, "maximum": 3600 },
												"fail_open": { "type": "boolean" },
												"get_routes": { "type": "boolean" },
												"reject_code": { "type": "integer", "minimum": 400, "maximum": 699 },
												"extra_fields": { "type": "object" }
											},
											"additionalProperties": false
										}
									},
									{
										"if": { "properties": { "type": { "const": "cndr" } } },
										"then": {
											"properties": {
												"type": { "const": "cndr" },
												"mode": { "type": "string", "enum": ["restrict", "allow", "reject_anonymous"] },
												"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"] },
												"effective_caller_id_number": { "type": "string", "minLength": 1, "maxLength": 64 },
												"effective_caller_id_name": { "type": "string", "maxLength": 64 },
												"reject_code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 433 }
											},
											"required": ["mode"],
											"additionalProperties": false
										}
									}
								]
							}
						}
					},
					"required": ["name", "match", "actions"],
					"additionalProperties": false
				}
			}
		}
	},
	"required": ["profiles"],
	"additionalProperties": false
})";

inline constexpr const char* C_DialPlanExample = R"(
{
	"profiles": {
		"common": [
			{
				"name": "load_test_playback",
				"enabled": true,
				"direction": "outbound",
				"match": { "destination": "^900000\\d{4}$" },
				"actions": [
					{ "type": "play", "file": "c:\\Epi\\audio\\test_8k.wav", "duration_seconds": 30 },
					{ "type": "hangup", "code": 200 }
				]
			},
			{
				"name": "proxy_to_carrier",
				"enabled": true,
				"match": {
					"destination": "^9(\\d+)$"
				},
				"actions": [
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup"] },
					{ "type": "route", "target": "gateway", "gateways": ["carrier_b", "carrier_c"] }
				]
			},
			{
				"name": "route_to_phones",
				"enabled": true,
				"match": {
					"destination": "^10\\d{2}$"
				},
				"actions": [
					{ "type": "route", "target": "extension" }
				]
			},
			{
				"name": "sim_answer_play",
				"enabled": true,
				"match": {
					"destination": "^1000$"
				},
				"actions": [
					{ "type": "ringing" },
					{ "type": "sleep", "duration_ms": 500 },
					{ "type": "answer", "connect_ratio": 80 },
					{ "type": "play", "file": "c:\\Epi\\audio\\test_8k.wav", "duration_seconds": 15 },
					{ "type": "hangup", "code": 200 }
				]
			},
			{
				"name": "sim_busy",
				"enabled": true,
				"match": {
					"destination": "^4860$"
				},
				"actions": [
					{ "type": "reject", "code": 486 }
				]
			},
			{
				"name": "call_registered_ext",
				"direction": "inbound",
				"match": { "destination": "^(10[0-9]{2}|2001)$" },
				"actions": [
					{ "type": "route", "target": "extension", "profile": "internal" }
				]
			},
			{
				"name": "phone_to_pstn",
				"direction": "inbound",
				"match": { "caller": "^10[0-9]{2}$", "destination": "^[0-9]{10}$" },
				"actions": [
					{ "type": "route", "target": "gateway", "gateways": ["trunk1"] }
				]
			},
			{
				"name": "phones_to_pstn",
				"enabled": true,
				"match": { "caller": "^10\\d{2}$", "destination": "^[0-9]{10}$" },
				"actions": [
					{
						"type": "siprec",
						"gateways": ["srs_primary", "srs_backup"],
						"stream_leg": "both",
						"trigger": "answered"
					},
					{
						"type": "route",
						"target": "gateway",
						"gateways": ["carrier_b", "carrier_c"]
					}
				]
			},
			{
				"name": "recorded_ivr",
				"enabled": true,
				"match": { "destination": "^1000$" },
				"actions": [
					{ "type": "answer" },
					{ "type": "siprec", "gateways": ["srs_primary", "srs_backup"], "stream_leg": "both" },
					{ "type": "play", "file": "c:\\Epi\\audio\\test_8k.wav", "duration_seconds": 15 },
					{ "type": "hangup", "code": 200 }
				]
			}
		]
	}
})";

inline constexpr const char* C_ReloadRoutesSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": { "const": "request_reload_routes" },
	  "event_data": {
		"type": "object",
		"properties": {
		  "tenant_id": {"type": "string", "minLength": 1, "maxLength": 50}
		},
		"additionalProperties": false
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
	  "event_name": { "const": "request_reload_gateway" },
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
	  "event_name": { "const": "request_reload_profile" },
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

// One directory per tenant: <tenants_dir>/<tenant_id>/<tenant_id>_acl_ext.json
// (and optional <tenants_dir>/<tenant_id>/<app>_rules.json for Stage 2 dialplan rules).
// In central snapshots, Stage 2 rules are embedded as tenants[i].routes.
inline constexpr const char* C_TenantSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
		"enable": { "type": "boolean", "default": true },
		"domains": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 1, "maxLength": 255 }
		},
		"routes": { "type": "object" },
		"lists": {
			"type": "object",
			"propertyNames": { "pattern": "^[A-Za-z0-9_-]{1,64}$" },
			"additionalProperties": {
				"type": "array",
				"items": { "type": "string", "minLength": 1, "maxLength": 128 }
			}
		},
		"tls_cert_dir": { "type": "string", "minLength": 2, "maxLength": 200 },
		"tls_password": { "type": "string", "minLength": 1, "maxLength": 100 },
		"tls_certs": {
			"type": "array",
			"items": {
				"type": "object",
				"properties": {
					"domain": { "type": "string", "minLength": 1, "maxLength": 255 },
					"tls_cert_dir": { "type": "string", "minLength": 2, "maxLength": 200 },
					"tls_password": { "type": "string", "minLength": 1, "maxLength": 100 }
				},
				"required": [ "domain", "tls_cert_dir" ],
				"additionalProperties": false
			}
		},
		"profiles": {
			"type": "object",
			"propertyNames": { "minLength": 1, "maxLength": 64 },
			"additionalProperties": {
				"type": "object",
				"properties": {
					"auth_calls": { "type": "boolean" },
					"password": { "type": "string", "minLength": 1, "maxLength": 128 },
					"allow_cidrs": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 2, "maxLength": 50 }
					},
					"deny_cidrs": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 2, "maxLength": 50 }
					},
					"extensions": {
						"type": "array",
						"items": {
							"type": "object",
							"properties": {
								"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
								"enabled": { "type": "boolean", "default": true },
								"auth_username": { "type": "string", "minLength": 1, "maxLength": 128 },
								"password": { "type": "string", "minLength": 1, "maxLength": 128 },
								"display_name": { "type": "string", "maxLength": 50, "pattern": "^[^\\r\\n]*$" },
								"email": {
									"type": "string",
									"maxLength": 254,
									"oneOf": [
										{ "const": "" },
										{ "format": "email" }
									]
								},
								"allow_cidrs": {
									"type": "array",
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 2, "maxLength": 50 }
								},
								"deny_cidrs": {
									"type": "array",
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 2, "maxLength": 50 }
								},
								"voicemail": {
									"type": "object",
									"properties": {
										"enable": { "type": "boolean", "default": true },
										"pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
										"max_messages": { "type": "integer", "minimum": 1, "maximum": 1000 }
									},
									"additionalProperties": false
								},
								"call_forwarding": {
									"type": "object",
									"properties": {
										"forward_all": {
											"type": "object",
											"properties": {
												"enable": { "type": "boolean", "default": false },
												"destination": { "type": "string", "maxLength": 64 }
											},
											"if": {
												"properties": { "enable": { "const": true } },
												"required": [ "enable" ]
											},
											"then": {
												"required": [ "destination" ],
												"properties": { "destination": { "minLength": 1 } }
											},
											"additionalProperties": false
										},
										"when_busy": {
											"type": "object",
											"properties": {
												"enable": { "type": "boolean", "default": false },
												"target": { "type": "string", "enum": ["voicemail", "number"], "default": "voicemail" },
												"destination": { "type": "string", "maxLength": 64 }
											},
											"if": {
												"properties": {
													"enable": { "const": true },
													"target": { "const": "number" }
												},
												"required": [ "enable", "target" ]
											},
											"then": {
												"required": [ "destination" ],
												"properties": { "destination": { "minLength": 1 } }
											},
											"additionalProperties": false
										},
										"when_not_answered": {
											"type": "object",
											"properties": {
												"enable": { "type": "boolean", "default": false },
												"target": { "type": "string", "enum": ["voicemail", "number"], "default": "voicemail" },
												"destination": { "type": "string", "maxLength": 64 },
												"ring_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 120 }
											},
											"if": {
												"properties": {
													"enable": { "const": true },
													"target": { "const": "number" }
												},
												"required": [ "enable", "target" ]
											},
											"then": {
												"required": [ "destination" ],
												"properties": { "destination": { "minLength": 1 } }
											},
											"additionalProperties": false
										},
										"when_unreachable": {
											"type": "object",
											"properties": {
												"enable": { "type": "boolean", "default": false },
												"target": { "type": "string", "enum": ["voicemail", "number"], "default": "voicemail" },
												"destination": { "type": "string", "maxLength": 64 }
											},
											"if": {
												"properties": {
													"enable": { "const": true },
													"target": { "const": "number" }
												},
												"required": [ "enable", "target" ]
											},
											"then": {
												"required": [ "destination" ],
												"properties": { "destination": { "minLength": 1 } }
											},
											"additionalProperties": false
										}
									},
									"additionalProperties": false
								},
								"calling_permissions": {
									"type": "object",
									"properties": {
										"local": { "type": "boolean", "default": true },
										"domestic": { "type": "boolean", "default": true },
										"international": { "type": "boolean", "default": false }
									},
									"additionalProperties": false
								},
								"effective_caller_id_number": { "type": "string", "maxLength": 64 },
								"effective_caller_id_name": { "type": "string", "maxLength": 64 },
								"cndr": {
									"type": "object",
									"properties": {
										"outbound_restrict": { "type": "boolean", "default": false },
										"inbound_restrict": { "type": "boolean", "default": false },
										"inbound_reject_anonymous": { "type": "boolean", "default": false },
										"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"] }
									},
									"additionalProperties": false
								}
							},
							"required": [ "extension" ],
							"additionalProperties": false
						}
					},
					"extension_ranges": {
						"type": "array",
						"items": {
							"type": "object",
							"properties": {
								"start": { "type": "string", "pattern": "^[0-9]{1,18}$" },
								"end": { "type": "string", "pattern": "^[0-9]{1,18}$" },
								"enabled": { "type": "boolean", "default": true },
								"password": { "type": "string", "minLength": 1, "maxLength": 128 },
								"allow_cidrs": {
									"type": "array",
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 2, "maxLength": 50 }
								},
								"deny_cidrs": {
									"type": "array",
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 2, "maxLength": 50 }
								},
								"voicemail": {
									"type": "object",
									"properties": {
										"enable": { "type": "boolean", "default": true },
										"pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
										"max_messages": { "type": "integer", "minimum": 1, "maximum": 1000 }
									},
									"additionalProperties": false
								},
								"calling_permissions": {
									"type": "object",
									"properties": {
										"local": { "type": "boolean", "default": true },
										"domestic": { "type": "boolean", "default": true },
										"international": { "type": "boolean", "default": false }
									},
									"additionalProperties": false
								},
								"effective_caller_id_number": { "type": "string", "maxLength": 64 },
								"effective_caller_id_name": { "type": "string", "maxLength": 64 },
								"cndr": {
									"type": "object",
									"properties": {
										"outbound_restrict": { "type": "boolean", "default": false },
										"inbound_restrict": { "type": "boolean", "default": false },
										"inbound_reject_anonymous": { "type": "boolean", "default": false },
										"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"] }
									},
									"additionalProperties": false
								}
							},
							"required": [ "start", "end" ],
							"additionalProperties": false
						}
					}
				},
				"additionalProperties": false
			}
		},
		"hunt_groups": {
			"type": "array",
			"items": {
				"type": "object",
				"properties": {
					"name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
					"number": { "type": "string", "minLength": 1, "maxLength": 64 },
					"enabled": { "type": "boolean", "default": true },
					"display_name": { "type": "string", "maxLength": 64, "pattern": "^[^\\r\\n]*$" },
					"access": { "type": "string", "enum": ["internal_only", "did_enabled"], "default": "internal_only" },
					"dids": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 1, "maxLength": 64 }
					},
					"profile": { "type": "string", "minLength": 1, "maxLength": 64 },
					"mode": { "type": "string", "enum": ["sequential", "concurrent"], "default": "sequential" },
					"strategy": { "type": "string", "enum": ["list", "round_robin", "most_idle", "least_called"], "default": "list" },
					"max_parallel": { "type": "integer", "minimum": 1, "maximum": 64, "default": 10 },
					"ring_timeout_seconds": { "type": "integer", "minimum": 2, "maximum": 120, "default": 15 },
					"max_hunt_seconds": { "type": "integer", "minimum": 5, "maximum": 600, "default": 90 },
					"max_cycles": { "type": "integer", "minimum": 1, "maximum": 10, "default": 1 },
					"max_concurrent_calls": { "type": "integer", "minimum": 1, "maximum": 500, "default": 20 },
					"skip_busy_extensions": { "type": "boolean", "default": true },
					"wrap_up_seconds": { "type": "integer", "minimum": 0, "maximum": 300, "default": 0 },
					"ignore_member_forwarding": { "type": "boolean", "default": true },
					"caller_id_prefix": { "type": "string", "maxLength": 32, "pattern": "^[^\\r\\n]*$" },
					"ringback_file": { "type": "string", "maxLength": 300 },
					"pstn_confirm_answer": { "type": "boolean", "default": false },
					"pstn_confirm_digit": { "type": "string", "pattern": "^[0-9*#]$", "default": "1" },
					"pstn_confirm_timeout_seconds": { "type": "integer", "minimum": 2, "maximum": 30, "default": 8 },
					"pstn_confirm_prompt_file": { "type": "string", "maxLength": 300 },
					"gateways": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 1, "maxLength": 64 }
					},
					"calling_permissions": {
						"type": "object",
						"properties": {
							"local": { "type": "boolean", "default": true },
							"domestic": { "type": "boolean", "default": true },
							"international": { "type": "boolean", "default": false }
						},
						"additionalProperties": false
					},
					"effective_caller_id_number": { "type": "string", "maxLength": 64 },
					"effective_caller_id_name": { "type": "string", "maxLength": 64 },
					"cndr": {
						"type": "object",
						"properties": {
							"outbound_restrict": { "type": "boolean", "default": false },
							"inbound_restrict": { "type": "boolean", "default": false },
							"inbound_reject_anonymous": { "type": "boolean", "default": false },
							"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"] }
						},
						"additionalProperties": false
					},
					"ocs_account": { "type": "string", "maxLength": 128 },
					"allow_dynamic_suspend": { "type": "boolean", "default": true },
					"default_suspend_minutes": { "type": "integer", "minimum": 1, "maximum": 480, "default": 15 },
					"max_suspend_minutes": { "type": "integer", "minimum": 1, "maximum": 1440, "default": 480 },
					"members": {
						"type": "array",
						"minItems": 1,
						"items": {
							"type": "object",
							"required": [ "type" ],
							"properties": {
								"type": { "type": "string", "enum": ["extension", "extension_range", "pstn"] },
								"enabled": { "type": "boolean", "default": true }
							},
							"allOf": [
								{
									"if": { "properties": { "type": { "const": "extension" } } },
									"then": {
										"properties": {
											"type": { "const": "extension" },
											"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
											"enabled": { "type": "boolean", "default": true }
										},
										"required": [ "extension" ],
										"additionalProperties": false
									}
								},
								{
									"if": { "properties": { "type": { "const": "extension_range" } } },
									"then": {
										"properties": {
											"type": { "const": "extension_range" },
											"start": { "type": "string", "pattern": "^[0-9]{1,18}$" },
											"end": { "type": "string", "pattern": "^[0-9]{1,18}$" },
											"enabled": { "type": "boolean", "default": true }
										},
										"required": [ "start", "end" ],
										"additionalProperties": false
									}
								},
								{
									"if": { "properties": { "type": { "const": "pstn" } } },
									"then": {
										"properties": {
											"type": { "const": "pstn" },
											"number": { "type": "string", "minLength": 3, "maxLength": 64, "pattern": "^\\+?[0-9]{3,32}$" },
											"call_scope": { "type": "string", "enum": ["local", "domestic", "international"], "default": "domestic" },
											"gateways": {
												"type": "array",
												"uniqueItems": true,
												"items": { "type": "string", "minLength": 1, "maxLength": 64 }
											},
											"enabled": { "type": "boolean", "default": true }
										},
										"required": [ "number" ],
										"additionalProperties": false
									}
								}
							]
						}
					},
					"on_failure": {
						"type": "object",
						"properties": {
							"action": { "type": "string", "enum": ["reject", "voicemail", "hunt_group", "number", "play"], "default": "reject" },
							"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 },
							"mailbox": { "type": "string", "minLength": 1, "maxLength": 64 },
							"greeting": { "type": "string", "enum": ["auto", "unavailable", "busy", "none"], "default": "unavailable" },
							"target_group": { "type": "string", "minLength": 1, "maxLength": 64 },
							"destination": { "type": "string", "minLength": 1, "maxLength": 64 },
							"file": { "type": "string", "minLength": 1, "maxLength": 300 },
							"duration_seconds": { "type": "integer", "minimum": 1, "maximum": 300, "default": 15 }
						},
						"allOf": [
							{
								"if": { "properties": { "action": { "const": "voicemail" } }, "required": ["action"] },
								"then": { "required": ["mailbox"] }
							},
							{
								"if": { "properties": { "action": { "const": "hunt_group" } }, "required": ["action"] },
								"then": { "required": ["target_group"] }
							},
							{
								"if": { "properties": { "action": { "const": "number" } }, "required": ["action"] },
								"then": { "required": ["destination"] }
							},
							{
								"if": { "properties": { "action": { "const": "play" } }, "required": ["action"] },
								"then": { "required": ["file"] }
							}
						],
						"additionalProperties": false
					}
				},
				"required": [ "name", "number", "members" ],
				"allOf": [
					{
						"if": { "properties": { "access": { "const": "did_enabled" } }, "required": ["access"] },
						"then": { "required": ["dids"], "properties": { "dids": { "minItems": 1 } } }
					},
					{
						"if": { "properties": { "access": { "const": "internal_only" } }, "required": ["access"] },
						"then": { "properties": { "dids": { "maxItems": 0 } } }
					}
				],
				"additionalProperties": false
			}
		},
		"moh": {
			"type": "object",
			"properties": {
				"default_class": { "type": "string", "minLength": 1, "maxLength": 64 },
				"default_file": { "type": "string", "maxLength": 300 },
				"server_moh_on_hold": { "type": "boolean" }
			},
			"additionalProperties": false
		},
		"conference": {
			"type": "object",
			"properties": {
				"enable": { "type": "boolean", "default": true },
				"factory_user": { "type": "string", "minLength": 1, "maxLength": 64 },
				"factory_number": { "type": "string", "minLength": 1, "maxLength": 64 },
				"max_participants": { "type": "integer", "minimum": 2, "maximum": 200 },
				"max_duration_minutes": { "type": "integer", "minimum": 0, "maximum": 1440 },
				"entry_chime": { "type": "boolean" },
				"exit_chime": { "type": "boolean" },
				"moh_when_alone": { "type": "boolean" }
			},
			"additionalProperties": false
		},
		"conference_rooms": {
			"type": "array",
			"items": {
				"type": "object",
				"properties": {
					"name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
					"room_number": { "type": "string", "minLength": 1, "maxLength": 64 },
					"enabled": { "type": "boolean", "default": true },
					"display_name": { "type": "string", "maxLength": 64, "pattern": "^[^\\r\\n]*$" },
					"access": { "type": "string", "enum": ["internal_only", "did_enabled"], "default": "internal_only" },
					"dids": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 1, "maxLength": 64 }
					},
					"profile": { "type": "string", "minLength": 1, "maxLength": 64 },
					"host_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
					"participant_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
					"wait_for_host": { "type": "boolean", "default": false },
					"end_when_host_leaves": { "type": "boolean", "default": false },
					"max_participants": { "type": "integer", "minimum": 2, "maximum": 200, "default": 25 },
					"max_duration_minutes": { "type": "integer", "minimum": 0, "maximum": 1440, "default": 240 },
					"moh_when_alone": { "type": "boolean", "default": true },
					"moh_class": { "type": "string", "minLength": 1, "maxLength": 64 },
					"moh_file": { "type": "string", "maxLength": 300 },
					"entry_chime": { "type": "boolean", "default": true },
					"exit_chime": { "type": "boolean", "default": true },
					"announce_count": { "type": "boolean", "default": false },
					"record": { "type": "boolean", "default": false },
					"record_format": { "type": "string", "enum": ["pcm_wav", "wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"], "default": "pcm_wav" },
					"siprec_gateways": {
						"type": "array",
						"uniqueItems": true,
						"items": { "type": "string", "minLength": 1, "maxLength": 64 }
					},
					"schedule": {
						"type": "object",
						"properties": {
							"start_utc": { "type": "string", "minLength": 10, "maxLength": 40 },
							"end_utc": { "type": "string", "minLength": 10, "maxLength": 40 }
						},
						"additionalProperties": false
					}
				},
				"required": [ "name", "room_number" ],
				"allOf": [
					{
						"if": { "properties": { "access": { "const": "did_enabled" } }, "required": ["access"] },
						"then": { "required": ["dids"], "properties": { "dids": { "minItems": 1 } } }
					},
					{
						"if": { "properties": { "access": { "const": "internal_only" } }, "required": ["access"] },
						"then": { "properties": { "dids": { "maxItems": 0 } } }
					}
				],
				"additionalProperties": false
			}
		}
	},
	"required": [ "tenant_id" ],
	"additionalProperties": false
})";

// Standalone schema for a single hunt group object (used by IraProvisionAgent and unit tests).
inline constexpr const char* C_HuntGroupSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
		"number": { "type": "string", "minLength": 1, "maxLength": 64 },
		"enabled": { "type": "boolean", "default": true },
		"display_name": { "type": "string", "maxLength": 64, "pattern": "^[^\\r\\n]*$" },
		"access": { "type": "string", "enum": ["internal_only", "did_enabled"], "default": "internal_only" },
		"dids": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 1, "maxLength": 64 }
		},
		"profile": { "type": "string", "minLength": 1, "maxLength": 64 },
		"mode": { "type": "string", "enum": ["sequential", "concurrent"], "default": "sequential" },
		"strategy": { "type": "string", "enum": ["list", "round_robin", "most_idle", "least_called"], "default": "list" },
		"max_parallel": { "type": "integer", "minimum": 1, "maximum": 64, "default": 10 },
		"ring_timeout_seconds": { "type": "integer", "minimum": 2, "maximum": 120, "default": 15 },
		"max_hunt_seconds": { "type": "integer", "minimum": 5, "maximum": 600, "default": 90 },
		"max_cycles": { "type": "integer", "minimum": 1, "maximum": 10, "default": 1 },
		"max_concurrent_calls": { "type": "integer", "minimum": 1, "maximum": 500, "default": 20 },
		"skip_busy_extensions": { "type": "boolean", "default": true },
		"wrap_up_seconds": { "type": "integer", "minimum": 0, "maximum": 300, "default": 0 },
		"ignore_member_forwarding": { "type": "boolean", "default": true },
		"caller_id_prefix": { "type": "string", "maxLength": 32, "pattern": "^[^\\r\\n]*$" },
		"ringback_file": { "type": "string", "maxLength": 300 },
		"pstn_confirm_answer": { "type": "boolean", "default": false },
		"pstn_confirm_digit": { "type": "string", "pattern": "^[0-9*#]$", "default": "1" },
		"pstn_confirm_timeout_seconds": { "type": "integer", "minimum": 2, "maximum": 30, "default": 8 },
		"pstn_confirm_prompt_file": { "type": "string", "maxLength": 300 },
		"gateways": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 1, "maxLength": 64 }
		},
		"calling_permissions": {
			"type": "object",
			"properties": {
				"local": { "type": "boolean", "default": true },
				"domestic": { "type": "boolean", "default": true },
				"international": { "type": "boolean", "default": false }
			},
			"additionalProperties": false
		},
		"effective_caller_id_number": { "type": "string", "maxLength": 64 },
		"effective_caller_id_name": { "type": "string", "maxLength": 64 },
		"cndr": {
			"type": "object",
			"properties": {
				"outbound_restrict": { "type": "boolean", "default": false },
				"inbound_restrict": { "type": "boolean", "default": false },
				"inbound_reject_anonymous": { "type": "boolean", "default": false },
				"sip_cid_type": { "type": "string", "enum": ["pid", "rpid", "none"] }
			},
			"additionalProperties": false
		},
		"ocs_account": { "type": "string", "maxLength": 128 },
		"allow_dynamic_suspend": { "type": "boolean", "default": true },
		"default_suspend_minutes": { "type": "integer", "minimum": 1, "maximum": 480, "default": 15 },
		"max_suspend_minutes": { "type": "integer", "minimum": 1, "maximum": 1440, "default": 480 },
		"members": {
			"type": "array",
			"minItems": 1,
			"items": {
				"type": "object",
				"required": [ "type" ],
				"properties": {
					"type": { "type": "string", "enum": ["extension", "extension_range", "pstn"] },
					"enabled": { "type": "boolean", "default": true }
				},
				"allOf": [
					{
						"if": { "properties": { "type": { "const": "extension" } } },
						"then": {
							"properties": {
								"type": { "const": "extension" },
								"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
								"enabled": { "type": "boolean", "default": true }
							},
							"required": [ "extension" ],
							"additionalProperties": false
						}
					},
					{
						"if": { "properties": { "type": { "const": "extension_range" } } },
						"then": {
							"properties": {
								"type": { "const": "extension_range" },
								"start": { "type": "string", "pattern": "^[0-9]{1,18}$" },
								"end": { "type": "string", "pattern": "^[0-9]{1,18}$" },
								"enabled": { "type": "boolean", "default": true }
							},
							"required": [ "start", "end" ],
							"additionalProperties": false
						}
					},
					{
						"if": { "properties": { "type": { "const": "pstn" } } },
						"then": {
							"properties": {
								"type": { "const": "pstn" },
								"number": { "type": "string", "minLength": 3, "maxLength": 64, "pattern": "^\\+?[0-9]{3,32}$" },
								"call_scope": { "type": "string", "enum": ["local", "domestic", "international"], "default": "domestic" },
								"gateways": {
									"type": "array",
									"uniqueItems": true,
									"items": { "type": "string", "minLength": 1, "maxLength": 64 }
								},
								"enabled": { "type": "boolean", "default": true }
							},
							"required": [ "number" ],
							"additionalProperties": false
						}
					}
				]
			}
		},
		"on_failure": {
			"type": "object",
			"properties": {
				"action": { "type": "string", "enum": ["reject", "voicemail", "hunt_group", "number", "play"], "default": "reject" },
				"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 },
				"mailbox": { "type": "string", "minLength": 1, "maxLength": 64 },
				"greeting": { "type": "string", "enum": ["auto", "unavailable", "busy", "none"], "default": "unavailable" },
				"target_group": { "type": "string", "minLength": 1, "maxLength": 64 },
				"destination": { "type": "string", "minLength": 1, "maxLength": 64 },
				"file": { "type": "string", "minLength": 1, "maxLength": 300 },
				"duration_seconds": { "type": "integer", "minimum": 1, "maximum": 300, "default": 15 }
			},
			"allOf": [
				{
					"if": { "properties": { "action": { "const": "voicemail" } }, "required": ["action"] },
					"then": { "required": ["mailbox"] }
				},
				{
					"if": { "properties": { "action": { "const": "hunt_group" } }, "required": ["action"] },
					"then": { "required": ["target_group"] }
				},
				{
					"if": { "properties": { "action": { "const": "number" } }, "required": ["action"] },
					"then": { "required": ["destination"] }
				},
				{
					"if": { "properties": { "action": { "const": "play" } }, "required": ["action"] },
					"then": { "required": ["file"] }
				}
			],
			"additionalProperties": false
		}
	},
	"required": [ "name", "number", "members" ],
	"allOf": [
		{
			"if": { "properties": { "access": { "const": "did_enabled" } }, "required": ["access"] },
			"then": { "required": ["dids"], "properties": { "dids": { "minItems": 1 } } }
		},
		{
			"if": { "properties": { "access": { "const": "internal_only" } }, "required": ["access"] },
			"then": { "properties": { "dids": { "maxItems": 0 } } }
		}
	],
	"additionalProperties": false
})";

// Optional standalone file <tenants_dir>/<tenant_id>/hunt_groups.json
inline constexpr const char* C_HuntGroupsFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"hunt_groups": {
			"type": "array",
			"items": { "type": "object" }
		}
	},
	"required": [ "hunt_groups" ],
	"additionalProperties": false
})";

// Standalone schema for a single conference room object (used by IraProvisionAgent and unit tests).
inline constexpr const char* C_ConferenceRoomSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
		"room_number": { "type": "string", "minLength": 1, "maxLength": 64 },
		"enabled": { "type": "boolean", "default": true },
		"display_name": { "type": "string", "maxLength": 64, "pattern": "^[^\\r\\n]*$" },
		"access": { "type": "string", "enum": ["internal_only", "did_enabled"], "default": "internal_only" },
		"dids": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 1, "maxLength": 64 }
		},
		"profile": { "type": "string", "minLength": 1, "maxLength": 64 },
		"host_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
		"participant_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
		"wait_for_host": { "type": "boolean", "default": false },
		"end_when_host_leaves": { "type": "boolean", "default": false },
		"max_participants": { "type": "integer", "minimum": 2, "maximum": 200, "default": 25 },
		"max_duration_minutes": { "type": "integer", "minimum": 0, "maximum": 1440, "default": 240 },
		"moh_when_alone": { "type": "boolean", "default": true },
		"moh_class": { "type": "string", "minLength": 1, "maxLength": 64 },
		"moh_file": { "type": "string", "maxLength": 300 },
		"entry_chime": { "type": "boolean", "default": true },
		"exit_chime": { "type": "boolean", "default": true },
		"announce_count": { "type": "boolean", "default": false },
		"record": { "type": "boolean", "default": false },
		"record_format": { "type": "string", "enum": ["pcm_wav", "wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"], "default": "pcm_wav" },
		"siprec_gateways": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 1, "maxLength": 64 }
		},
		"schedule": {
			"type": "object",
			"properties": {
				"start_utc": { "type": "string", "minLength": 10, "maxLength": 40 },
				"end_utc": { "type": "string", "minLength": 10, "maxLength": 40 }
			},
			"additionalProperties": false
		}
	},
	"required": [ "name", "room_number" ],
	"allOf": [
		{
			"if": { "properties": { "access": { "const": "did_enabled" } }, "required": ["access"] },
			"then": { "required": ["dids"], "properties": { "dids": { "minItems": 1 } } }
		},
		{
			"if": { "properties": { "access": { "const": "internal_only" } }, "required": ["access"] },
			"then": { "properties": { "dids": { "maxItems": 0 } } }
		}
	],
	"additionalProperties": false
})";

// Optional standalone file <tenants_dir>/<tenant_id>/conference_rooms.json
inline constexpr const char* C_ConferenceRoomsFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"conference_rooms": {
			"type": "array",
			"items": { "type": "object" }
		}
	},
	"required": [ "conference_rooms" ],
	"additionalProperties": false
})";

inline constexpr const char* C_ReloadTenantSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": { "const": "request_reload_tenant" },
	  "event_data": {
		"type": "object",
		"properties": {
		  "tenant_id": {"type": "string", "minLength": 2, "maxLength": 50}
		},
		"required": ["tenant_id"]
	  }
	},
	"required": ["event_name", "event_data"],
	"additionalProperties": false
})";
