#pragma once
#include "ira_voip_json_schema.hpp"

// Standalone schema for IraSwitch Swarm dedicated cluster interconnect configuration.
inline constexpr const char* C_ClusterConfigSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"enable": { "type": "boolean", "default": false },
		"sip_host": { "type": "string", "minLength": 2, "maxLength": 64 },
		"contact_host": { "type": "string", "minLength": 2, "maxLength": 64 },
		"sip_port": { "type": "integer", "minimum": 1024, "maximum": 65535, "default": 5090 },
		"tls_port": { "type": "integer", "minimum": 1024, "maximum": 65535, "default": 5091 },
		"transport": { "type": "string", "enum": ["tcp", "tls", "udp"], "default": "tcp" },
		"tls_cert_dir": { "type": "string", "minLength": 2, "maxLength": 200 },
		"tls_password": { "type": "string", "minLength": 1, "maxLength": 100 },
		"media_ip": { "type": "string", "minLength": 2, "maxLength": 64 },
		"media_public_ip": { "type": "string", "minLength": 2, "maxLength": 64 },
		"rtp_port_min": { "type": "integer", "minimum": 1024, "maximum": 65534, "default": 46000 },
		"rtp_port_max": { "type": "integer", "minimum": 1025, "maximum": 65535, "default": 50000 },
		"max_channels": { "type": "integer", "minimum": 10, "maximum": 25000, "default": 5000 },
		"sip_shards": { "type": "integer", "minimum": 0, "maximum": 64, "default": 1 },
		"enable_sip_logging": { "type": "boolean", "default": false },
		"shared_secret": { "type": "string", "minLength": 8, "maxLength": 256 },
		"shared_secret_env": { "type": "string", "minLength": 1, "maxLength": 128 },
		"allowed_cidrs": {
			"type": "array",
			"uniqueItems": true,
			"items": { "type": "string", "minLength": 2, "maxLength": 64 }
		},
		"max_hops": { "type": "integer", "minimum": 1, "maximum": 5, "default": 2 },
		"peer_heartbeat_seconds": { "type": "integer", "minimum": 2, "maximum": 120, "default": 10 },
		"peer_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 300, "default": 35 }
	},
	"additionalProperties": false,
	"allOf": [
		{
			"if": {
				"properties": {
					"enable": { "const": true },
					"transport": { "const": "tls" }
				},
				"required": ["enable", "transport"]
			},
			"then": { "required": ["tls_cert_dir"] }
		}
	]
})";

// IraSwitch is the primary PBX / telephony switch inheriting all IraVoip
// configuration and dialplan capabilities (including local media IVR, B2BUA
// routing, SIPREC SRC, local recording, NATS events, CGRateS OCS, and
// IraSwitch-only Cluster-Wide Single-Owner Registration / Swarm B2BUA relay).
// SIPREC SRS (Session Recording Server) is intentionally not part of IraSwitch.
inline constexpr const char* C_SwitchConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "config_mode": {"type": "string", "enum": ["local", "central"], "default": "local"},
	  "node_id": {"type": "string", "minLength": 1, "maxLength": 128},
	  "role": {"type": "string", "minLength": 1, "maxLength": 64},
	  "allow_cached_fallback": {"type": "boolean", "default": true},
	  "central_fetch_timeout_seconds": {"type": "integer", "minimum": 1, "maximum": 120, "default": 15},
	  "central_retry_interval_seconds": {"type": "integer", "minimum": 1, "maximum": 300, "default": 5},
	  "tenant_id": {"type": "string", "minLength": 2, "maxLength": 50},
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
	  "cluster": {
		"type": "object",
		"properties": {
			"enable": { "type": "boolean", "default": false },
			"sip_host": { "type": "string", "minLength": 2, "maxLength": 64 },
			"contact_host": { "type": "string", "minLength": 2, "maxLength": 64 },
			"sip_port": { "type": "integer", "minimum": 1024, "maximum": 65535, "default": 5090 },
			"tls_port": { "type": "integer", "minimum": 1024, "maximum": 65535, "default": 5091 },
			"transport": { "type": "string", "enum": ["tcp", "tls", "udp"], "default": "tcp" },
			"tls_cert_dir": { "type": "string", "minLength": 2, "maxLength": 200 },
			"tls_password": { "type": "string", "minLength": 1, "maxLength": 100 },
			"media_ip": { "type": "string", "minLength": 2, "maxLength": 64 },
			"media_public_ip": { "type": "string", "minLength": 2, "maxLength": 64 },
			"rtp_port_min": { "type": "integer", "minimum": 1024, "maximum": 65534, "default": 46000 },
			"rtp_port_max": { "type": "integer", "minimum": 1025, "maximum": 65535, "default": 50000 },
			"max_channels": { "type": "integer", "minimum": 10, "maximum": 25000, "default": 5000 },
			"sip_shards": { "type": "integer", "minimum": 0, "maximum": 64, "default": 1 },
			"enable_sip_logging": { "type": "boolean", "default": false },
			"shared_secret": { "type": "string", "minLength": 8, "maxLength": 256 },
			"shared_secret_env": { "type": "string", "minLength": 1, "maxLength": 128 },
			"allowed_cidrs": {
				"type": "array",
				"uniqueItems": true,
				"items": { "type": "string", "minLength": 2, "maxLength": 64 }
			},
			"max_hops": { "type": "integer", "minimum": 1, "maximum": 5, "default": 2 },
			"peer_heartbeat_seconds": { "type": "integer", "minimum": 2, "maximum": 120, "default": 10 },
			"peer_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 300, "default": 35 }
		},
		"additionalProperties": false,
		"allOf": [
			{
				"if": {
					"properties": {
						"enable": { "const": true },
						"transport": { "const": "tls" }
					},
					"required": ["enable", "transport"]
				},
				"then": { "required": ["tls_cert_dir"] }
			}
		]
	  },
	  "ocs": {
		"type": "object",
		"properties": {
			"enable": { "type": "boolean", "default": false },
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
			"get_routes": { "type": "boolean", "default": false },
			"authorize_all_calls": { "type": "boolean", "default": false },
			"reject_code": { "type": "integer", "minimum": 400, "maximum": 699, "default": 402 },
			"retry_attempts": { "type": "integer", "minimum": 0, "maximum": 5, "default": 2 },
			"retry_backoff_ms": { "type": "integer", "minimum": 50, "maximum": 10000, "default": 500 },
			"circuit_breaker_threshold": { "type": "integer", "minimum": 0, "maximum": 100, "default": 5 },
			"circuit_breaker_cooldown_seconds": { "type": "integer", "minimum": 1, "maximum": 300, "default": 15 },
			"send_idempotency_header": { "type": "boolean", "default": true },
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
		"allOf": [
			{
				"if": { "properties": { "enable": { "const": true } }, "required": ["enable"] },
				"then": { "required": ["url"] }
			}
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
				"max_channels": {"type": "integer", "minimum": 10, "maximum": 25000, "default": 5000},
				"proxy_host": { "type": "string", "minLength": 7, "maxLength": 50 },
				"contact_host": { "type": "string", "minLength": 7, "maxLength": 50 },
				"tls_cert_dir": {"type": "string", "minLength": 2, "maxLength": 200},
				"tls_password": {"type": "string", "minLength": 2, "maxLength": 100},
				"proxy_sip_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5060 },
				"proxy_tls_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5061 },
				"proxy_ws_port":  {"type": "integer", "minimum": 0, "maximum": 65535, "default": 0 },
				"proxy_wss_port": {"type": "integer", "minimum": 0, "maximum": 65535, "default": 0 },
				"enable_reinvite": {"type": "boolean", "default": true },
				"media_ip":        { "type": "string", "minLength": 2, "maxLength": 50 },
				"media_public_ip": { "type": "string", "minLength": 2, "maxLength": 50 },
				"rtp_port_min":    { "type": "integer", "minimum": 1024, "maximum": 65534, "default": 16000 },
				"rtp_port_max":    { "type": "integer", "minimum": 1025, "maximum": 65535, "default": 45999 },
				"sip_shards":   {"type": "integer", "minimum": 0, "maximum": 64, "default": 0 },
				"enable_sip_logging": {"type": "boolean", "default": false},
				"phone_registration": {
					"type": "object",
					"properties": {
						"enable": { "type": "boolean", "default": false },
						"auth_calls": { "type": "boolean", "default": true },
						"realm": { "type": "string", "minLength": 1, "maxLength": 255 },
						"min_expires": { "type": "integer", "minimum": 30, "maximum": 3600, "default": 60 },
						"max_expires": { "type": "integer", "minimum": 60, "maximum": 86400, "default": 3600 },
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
			"required": [ "name", "proxy_host", "proxy_sip_port" ]
		}
	  }
	},
	"oneOf": [
		{
			"properties": { "config_mode": { "enum": [ "central" ] } },
			"required": [ "config_mode" ]
		},
		{
			"properties": { "config_mode": { "enum": [ "local" ] } },
			"required": [ "tenant_id", "profiles" ]
		}
	]
})";
inline constexpr const char* C_SwitchDialPlanSchema = C_DialPlanSchema;

inline constexpr const char* C_SwitchDialPlanExample = R"(
{
	"profiles": {
		"internal": [
			{
				"name": "internal_extensions",
				"enabled": true,
				"match": {
					"destination": "^10\\d{2}$"
				},
				"actions": [
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup"] },
					{ "type": "route", "target": "extension" }
				]
			},
			{
				"name": "ivr_auto_attendant",
				"enabled": true,
				"match": {
					"destination": "^5000$"
				},
				"actions": [
					{ "type": "ringing" },
					{ "type": "sleep", "duration_ms": 500 },
					{ "type": "answer" },
					{ "type": "play", "file": "/var/lib/iravoice/audio/welcome.wav", "duration_seconds": 30 },
					{ "type": "hangup", "code": 200 }
				]
			},
			{
				"name": "pstn_outbound_with_ocs",
				"enabled": true,
				"match": {
					"destination": "^9(\\d+)$"
				},
				"actions": [
					{ "type": "ocs", "enable": true, "request_type": "*prepaid", "get_routes": true },
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup"] },
					{ "type": "siprec", "gateways": ["iratap_srs"], "stream_leg": "both", "trigger": "answered" },
					{ "type": "route", "target": "gateway", "gateways": ["carrier_a", "carrier_b"] }
				]
			}
		]
	}
})";
