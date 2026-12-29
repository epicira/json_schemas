#pragma once

inline constexpr const char* C_ConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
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
			"url": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://" },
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
				"additionalProperties": false
			},
			"auth": {
				"type": "object",
				"properties": {
					"type": { "type": "string", "enum": ["none", "bearer_static", "oauth2_client_credentials", "jwt_bearer"], "default": "none" },
					"token": { "type": "string", "minLength": 1, "maxLength": 4096 },
					"token_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"token_url": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://" },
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
				"additionalProperties": false
			}
		},
		"additionalProperties": false,
		"anyOf": [
			{ "not": { "properties": { "enable": { "enum": [true] } }, "required": ["enable"] } },
			{ "properties": { "mode": { "enum": ["none", "cdr_only"] } }, "required": ["mode"] },
			{ "required": ["url"] }
		]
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
			"required": [ "name", "proxy_host", "proxy_sip_port" ]
		}
	  }
	},
	"not": {
		"anyOf": [
			{ "required": [ "tenant_id" ] },
			{ "required": [ "cluster" ] }
		]
	},
	"oneOf": [
		{
			"properties": { "config_mode": { "enum": [ "central" ] } },
			"required": [ "config_mode" ]
		},
		{
			"properties": { "config_mode": { "enum": [ "local" ] } },
			"required": [ "profiles" ]
		}
	]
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
	"$schema": "http://json-schema.org/draft-04/schema#",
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
		"expire_seconds":  {"type": "integer", "minimum": 60, "maximum": 86400, "default": 3600},
		"retry_seconds":   {"type": "integer", "minimum": 5, "maximum": 3600, "default": 30}
	},
	"required": ["profile", "proxy"],
	"additionalProperties": false,
	"allOf": [
		{
			"anyOf": [
				{ "not": { "properties": { "register": { "enum": [true] } }, "required": ["register"] } },
				{ "required": ["username", "password"] }
			]
		},
		{
			"anyOf": [
				{ "not": { "properties": { "accept_register": { "enum": [true] } }, "required": ["accept_register"] } },
				{ "required": ["username", "password"] }
			]
		}
	],
	"not": {
		"properties": { "register": { "enum": [true] }, "accept_register": { "enum": [true] } },
		"required": ["register", "accept_register"]
	}
})";

// Stage 1 main dialplan schema: used ONLY when tenant_id is not yet known (e.g. shared inbound gateways).
// Matches destination, caller, source gateway(s), and SIP headers to assign tenant_id or reject early.
inline constexpr const char* C_MainDialPlanSchema = R"(
{
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
		"profiles": {
			"type": "object",
			"minProperties": 1,
			"additionalProperties": {
				"type": "array",
				"minItems": 1,
				"items": {
					"type": "object",
					"properties": {
						"name": { "type": "string", "minLength": 1 },
						"enabled": { "type": "boolean", "default": true },
						"direction": { "type": "string", "enum": ["inbound"], "default": "inbound" },
						"match": {
							"type": "object",
							"properties": {
								"destination": { "type": "string", "minLength": 1 },
								"caller": { "type": "string", "minLength": 1 },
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
									"additionalProperties": { "type": "string", "minLength": 1 }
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
								"oneOf": [
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["set_tenant"] },
											"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 }
										},
										"required": ["type", "tenant_id"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["reject"] },
											"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 }
										},
										"required": ["type"],
										"additionalProperties": false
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
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
		"profiles": {
			"type": "object",
			"minProperties": 1,
			"additionalProperties": {
				"type": "array",
				"minItems": 1,
				"items": {
					"type": "object",
					"properties": {
						"name": { "type": "string", "minLength": 1 },
						"enabled": { "type": "boolean", "default": true },
						"direction": { "type": "string", "enum": ["inbound", "outbound"], "default": "inbound" },
						"match": {
							"type": "object",
							"properties": {
								"destination": { "type": "string", "minLength": 1 },
								"caller": { "type": "string", "minLength": 1 },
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
									"additionalProperties": { "type": "string", "minLength": 1 }
								}
							},
							"minProperties": 1,
							"additionalProperties": false
						},
						"actions": {
							"type": "array",
							"minItems": 1,
							"items": {
								"oneOf": [
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["route"] },
											"target": { "type": "string", "enum": ["gateway"] },
											"gateways": {
												"type": "array",
												"minItems": 1,
												"items": { "type": "string", "minLength": 1 }
											}
										},
										"required": ["type", "target", "gateways"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["route"] },
											"target": { "type": "string", "enum": ["extension"] },
											"profile": { "type": "string", "minLength": 1 }
										},
										"required": ["type", "target"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["ringing"] }
										},
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["answer"] },
											"connect_ratio": { "type": "integer", "minimum": 0, "maximum": 100, "default": 100 }
										},
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["sleep"] },
											"duration_ms": { "type": "integer", "minimum": 0, "maximum": 600000 }
										},
										"required": ["type", "duration_ms"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["play"] },
											"file": { "type": "string", "minLength": 1 },
											"duration_seconds": { "type": "integer", "minimum": 1 }
										},
										"required": ["type", "file", "duration_seconds"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["reject"] },
											"code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 }
										},
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["hangup"] },
											"code": { "type": "integer", "minimum": 200, "maximum": 699, "default": 200 }
										},
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["siprec"] },
											"gateways": {
												"type": "array",
												"minItems": 1,
												"items": { "type": "string", "minLength": 1 }
											},
											"stream_leg": { "type": "string", "enum": ["both", "aleg", "bleg"], "default": "both" },
											"trigger": { "type": "string", "enum": ["answered", "early"], "default": "answered" }
										},
										"required": ["type", "gateways"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["event"] },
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
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["set_call_param"] },
											"params": { "type": "object" }
										},
										"required": ["type", "params"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["record"] },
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
										"required": ["type"],
										"additionalProperties": false
									},
									{
										"type": "object",
										"properties": {
											"type": { "type": "string", "enum": ["ocs"] },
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
										"required": ["type"],
										"additionalProperties": false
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
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_reload_routes"]},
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
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_reload_gateway"]},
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
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_reload_profile"]},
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
	"$schema": "http://json-schema.org/draft-04/schema#",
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
								"auth_username": { "type": "string", "minLength": 1, "maxLength": 128 },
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
								}
							},
							"required": [ "start", "end" ],
							"additionalProperties": false
						}
					}
				},
				"additionalProperties": false
			}
		}
	},
	"required": [ "tenant_id" ],
	"additionalProperties": false
})";

inline constexpr const char* C_ReloadTenantSchema = R"(
{
	"$schema": "http://json-schema.org/draft-04/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_reload_tenant"]},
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
