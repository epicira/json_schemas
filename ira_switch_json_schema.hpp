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
	"if": {
		"properties": {
			"enable": { "const": true },
			"transport": { "const": "tls" }
		},
		"required": ["enable", "transport"]
	},
	"then": {
		"required": ["tls_cert_dir"]
	}
})";

// Standalone schema for IraSwitch extension voicemail configuration.
inline constexpr const char* C_VoicemailConfigSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"enable": { "type": "boolean", "default": false },
		"storage": { "type": "string", "enum": ["nats_object_store", "s3"], "default": "nats_object_store" },
		"format": { "type": "string", "enum": ["pcm_wav", "ulaw_wav", "alaw_wav"], "default": "pcm_wav" },
		"default_max_duration_seconds": { "type": "integer", "minimum": 10, "maximum": 600, "default": 120 },
		"default_silence_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 60, "default": 5 },
		"silence_threshold_rms": { "type": "integer", "minimum": 0, "maximum": 10000, "default": 250 },
		"min_message_seconds": { "type": "integer", "minimum": 0, "maximum": 30, "default": 2 },
		"max_messages_per_mailbox": { "type": "integer", "minimum": 1, "maximum": 1000, "default": 100 },
		"retention_days": { "type": "integer", "minimum": 0, "maximum": 3650, "default": 30 },
		"default_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
		"prompts_dir": { "type": "string", "maxLength": 300 },
		"mwi_enable": { "type": "boolean", "default": true },
		"mwi_subscribe_expires_seconds": { "type": "integer", "minimum": 60, "maximum": 86400, "default": 3600 },
		"nats_object_store": {
			"type": "object",
			"properties": {
				"bucket": { "type": "string", "pattern": "^[A-Za-z0-9_-]{1,64}$", "default": "ira_voicemail" },
				"meta_bucket": { "type": "string", "pattern": "^[A-Za-z0-9_-]{1,64}$", "default": "ira_voicemail_meta" },
				"replicas": { "type": "integer", "minimum": 1, "maximum": 5, "default": 1 },
				"max_bytes_mb": { "type": "integer", "minimum": 1, "maximum": 1048576, "default": 2048 },
				"compression": { "type": "boolean", "default": false }
			},
			"additionalProperties": false
		},
		"s3": {
			"type": "object",
			"properties": {
				"endpoint": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://", "format": "uri" },
				"bucket": { "type": "string", "minLength": 1, "maxLength": 255 },
				"region": { "type": "string", "minLength": 1, "maxLength": 64, "default": "us-east-1" },
				"prefix": { "type": "string", "maxLength": 256, "default": "voicemail/" },
				"path_style": { "type": "boolean", "default": false },
				"access_key_id": { "type": "string", "maxLength": 256 },
				"access_key_id_env": { "type": "string", "minLength": 1, "maxLength": 128 },
				"secret_access_key": { "type": "string", "maxLength": 256 },
				"secret_access_key_env": { "type": "string", "minLength": 1, "maxLength": 128 },
				"session_token": { "type": "string", "maxLength": 2048 },
				"session_token_env": { "type": "string", "minLength": 1, "maxLength": 128 },
				"timeout_ms": { "type": "integer", "minimum": 500, "maximum": 60000, "default": 10000 },
				"tls_verify_peer": { "type": "boolean", "default": true },
				"tls_ca_cert_file": { "type": "string", "minLength": 1, "maxLength": 300 }
			},
			"required": ["endpoint", "bucket", "region"],
			"additionalProperties": false
		}
	},
	"additionalProperties": false,
	"if": {
		"properties": {
			"enable": { "const": true },
			"storage": { "const": "s3" }
		},
		"required": ["enable", "storage"]
	},
	"then": {
		"required": ["s3"]
	}
})";

// IraSwitch is the primary PBX / telephony switch inheriting all IraVoip
// configuration and dialplan capabilities (including local media IVR, B2BUA
// routing, SIPREC SRC, local recording, NATS events, CGRateS OCS, extension
// Voicemail + MWI, and IraSwitch-only Cluster-Wide Single-Owner Registration
// / Swarm B2BUA relay).
// SIPREC SRS (Session Recording Server) is intentionally not part of IraSwitch.
inline constexpr const char* C_SwitchConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "tenant_id": false,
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
		"if": {
			"properties": {
				"enable": { "const": true },
				"transport": { "const": "tls" }
			},
			"required": ["enable", "transport"]
		},
		"then": {
			"required": ["tls_cert_dir"]
		}
	  },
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
	  "voicemail": {
		"type": "object",
		"properties": {
			"enable": { "type": "boolean", "default": false },
			"storage": { "type": "string", "enum": ["nats_object_store", "s3"], "default": "nats_object_store" },
			"format": { "type": "string", "enum": ["pcm_wav", "ulaw_wav", "alaw_wav"], "default": "pcm_wav" },
			"default_max_duration_seconds": { "type": "integer", "minimum": 10, "maximum": 600, "default": 120 },
			"default_silence_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 60, "default": 5 },
			"silence_threshold_rms": { "type": "integer", "minimum": 0, "maximum": 10000, "default": 250 },
			"min_message_seconds": { "type": "integer", "minimum": 0, "maximum": 30, "default": 2 },
			"max_messages_per_mailbox": { "type": "integer", "minimum": 1, "maximum": 1000, "default": 100 },
			"retention_days": { "type": "integer", "minimum": 0, "maximum": 3650, "default": 30 },
			"default_pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
			"prompts_dir": { "type": "string", "maxLength": 300 },
			"mwi_enable": { "type": "boolean", "default": true },
			"mwi_subscribe_expires_seconds": { "type": "integer", "minimum": 60, "maximum": 86400, "default": 3600 },
			"nats_object_store": {
				"type": "object",
				"properties": {
					"bucket": { "type": "string", "pattern": "^[A-Za-z0-9_-]{1,64}$", "default": "ira_voicemail" },
					"meta_bucket": { "type": "string", "pattern": "^[A-Za-z0-9_-]{1,64}$", "default": "ira_voicemail_meta" },
					"replicas": { "type": "integer", "minimum": 1, "maximum": 5, "default": 1 },
					"max_bytes_mb": { "type": "integer", "minimum": 1, "maximum": 1048576, "default": 2048 },
					"compression": { "type": "boolean", "default": false }
				},
				"additionalProperties": false
			},
			"s3": {
				"type": "object",
				"properties": {
					"endpoint": { "type": "string", "minLength": 8, "maxLength": 512, "pattern": "^https?://", "format": "uri" },
					"bucket": { "type": "string", "minLength": 1, "maxLength": 255 },
					"region": { "type": "string", "minLength": 1, "maxLength": 64, "default": "us-east-1" },
					"prefix": { "type": "string", "maxLength": 256, "default": "voicemail/" },
					"path_style": { "type": "boolean", "default": false },
					"access_key_id": { "type": "string", "maxLength": 256 },
					"access_key_id_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"secret_access_key": { "type": "string", "maxLength": 256 },
					"secret_access_key_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"session_token": { "type": "string", "maxLength": 2048 },
					"session_token_env": { "type": "string", "minLength": 1, "maxLength": 128 },
					"timeout_ms": { "type": "integer", "minimum": 500, "maximum": 60000, "default": 10000 },
					"tls_verify_peer": { "type": "boolean", "default": true },
					"tls_ca_cert_file": { "type": "string", "minLength": 1, "maxLength": 300 }
				},
				"required": ["endpoint", "bucket", "region"],
				"additionalProperties": false
			}
		},
		"additionalProperties": false,
		"if": {
			"properties": {
				"enable": { "const": true },
				"storage": { "const": "s3" }
			},
			"required": ["enable", "storage"]
		},
		"then": {
			"required": ["s3"]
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

// Dedicated IraSwitch Stage-2 tenant dialplan schema.
// Extends C_DialPlanSchema with IraSwitch-only extension Voicemail support:
//   - "route" with "target": "extension" accepts "ring_timeout_seconds" and "on_failure"
//   - top-level "voicemail" action for direct deposit or *97/*98 retrieval
inline constexpr const char* C_SwitchDialPlanSchema = R"(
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
										"enum": ["route", "voicemail", "ringing", "answer", "sleep", "play", "reject", "hangup", "siprec", "event", "set_call_param", "record", "ocs", "cndr"]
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
													"profile": { "type": "string", "minLength": 1 },
													"ring_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 120, "default": 25 },
													"on_failure": {
														"type": "object",
														"properties": {
															"conditions": {
																"type": "array",
																"minItems": 1,
																"uniqueItems": true,
																"items": {
																	"type": "string",
																	"enum": ["no_answer", "busy", "unavailable", "rejected", "any"]
																}
															},
															"actions": {
																"type": "array",
																"minItems": 1,
																"items": {
																	"type": "object",
																	"required": ["type"],
																	"properties": {
																		"type": { "type": "string", "enum": ["voicemail", "reject"] }
																	},
																	"if": { "properties": { "type": { "const": "voicemail" } } },
																	"then": {
																		"properties": {
																			"type": { "const": "voicemail" },
																			"mode": { "const": "deposit", "default": "deposit" },
																			"mailbox": { "type": "string", "minLength": 1, "maxLength": 64 },
																			"greeting": { "type": "string", "enum": ["auto", "unavailable", "busy", "none"], "default": "auto" },
																			"max_duration_seconds": { "type": "integer", "minimum": 10, "maximum": 600 },
																			"silence_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 60 },
																			"beep": { "type": "boolean", "default": true }
																		},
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
														"required": ["conditions", "actions"],
														"additionalProperties": false
													}
												},
												"additionalProperties": false
											}
										}
									},
									{
										"if": { "properties": { "type": { "const": "voicemail" } } },
										"then": {
											"required": ["mode"],
											"properties": {
												"mode": { "type": "string", "enum": ["deposit", "retrieve"] }
											},
											"if": { "properties": { "mode": { "const": "deposit" } } },
											"then": {
												"properties": {
													"type": { "const": "voicemail" },
													"mode": { "const": "deposit" },
													"mailbox": { "type": "string", "minLength": 1, "maxLength": 64 },
													"greeting": { "type": "string", "enum": ["auto", "unavailable", "busy", "none"], "default": "auto" },
													"max_duration_seconds": { "type": "integer", "minimum": 10, "maximum": 600 },
													"silence_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 60 },
													"beep": { "type": "boolean", "default": true }
												},
												"additionalProperties": false
											},
											"else": {
												"properties": {
													"type": { "const": "voicemail" },
													"mode": { "const": "retrieve" },
													"mailbox": { "type": "string", "minLength": 1, "maxLength": 64 },
													"prompt_mailbox": { "type": "boolean", "default": false },
													"require_pin": { "type": "boolean", "default": true }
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
														"enum": ["dialing", "bridging", "ringing", "answered", "hangup", "voicemail"]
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
																"enum": ["dialing", "bridging", "ringing", "answered", "hangup", "voicemail"]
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

inline constexpr const char* C_SwitchDialPlanExample = R"(
{
	"profiles": {
		"internal": [
			{
				"name": "voicemail_own_mailbox",
				"enabled": true,
				"match": {
					"destination": "^\\*97$"
				},
				"actions": [
					{ "type": "voicemail", "mode": "retrieve", "require_pin": true }
				]
			},
			{
				"name": "voicemail_any_mailbox",
				"enabled": true,
				"match": {
					"destination": "^\\*98$"
				},
				"actions": [
					{ "type": "voicemail", "mode": "retrieve", "prompt_mailbox": true, "require_pin": true }
				]
			},
			{
				"name": "internal_extensions",
				"enabled": true,
				"match": {
					"destination": "^10\\d{2}$"
				},
				"actions": [
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup", "voicemail"] },
					{
						"type": "route",
						"target": "extension",
						"ring_timeout_seconds": 25,
						"on_failure": {
							"conditions": ["no_answer", "busy", "unavailable"],
							"actions": [
								{
									"type": "voicemail",
									"mode": "deposit",
									"greeting": "auto",
									"max_duration_seconds": 120,
									"silence_timeout_seconds": 5,
									"beep": true
								}
							]
						}
					}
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
