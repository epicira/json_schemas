#pragma once

inline constexpr const char* C_ProvisionAgentConfSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"postgres": {
			"type": "object",
			"properties": {
				"host": { "type": "string", "minLength": 1, "maxLength": 255 },
				"port": { "type": "integer", "minimum": 1, "maximum": 65535, "default": 5432 },
				"database": { "type": "string", "minLength": 1, "maxLength": 128 },
				"user": { "type": "string", "minLength": 1, "maxLength": 128 },
				"password": { "type": "string", "maxLength": 256 },
				"sslmode": { "type": "string", "enum": ["disable", "allow", "prefer", "require", "verify-ca", "verify-full"], "default": "prefer" },
				"connect_timeout_seconds": { "type": "integer", "minimum": 1, "maximum": 120, "default": 10 },
				"pool_size": { "type": "integer", "minimum": 1, "maximum": 64, "default": 4 },
				"application_name": { "type": "string", "minLength": 1, "maxLength": 64, "default": "IraProvisionAgent" }
			},
			"required": ["host", "database", "user"],
			"additionalProperties": false
		},
		"auto_migrate": { "type": "boolean", "default": true },
		"listen_notify_enabled": { "type": "boolean", "default": true },
		"listen_channel": { "type": "string", "minLength": 1, "maxLength": 63, "default": "ira_provision_changes" },
		"notify_debounce_ms": { "type": "integer", "minimum": 50, "maximum": 30000, "default": 500 },
		"reconcile_interval_seconds": { "type": "integer", "minimum": 0, "maximum": 3600, "default": 30 },
		"push_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 60000, "default": 5000 },
		"push_retry_count": { "type": "integer", "minimum": 0, "maximum": 10, "default": 2 },
		"push_retry_backoff_ms": { "type": "integer", "minimum": 100, "maximum": 30000, "default": 1000 },
		"auto_push_on_change": { "type": "boolean", "default": true },
		"eventlog_level": { "type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"], "default": "info" }
	},
	"required": ["postgres"],
	"additionalProperties": false
})";

inline constexpr const char* C_ApplyConfigSnapshotSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "type": "string", "enum": [ "request_apply_config_snapshot" ] },
		"event_data": {
			"type": "object",
			"properties": {
				"config_version": { "type": "integer", "minimum": 1 },
				"config_hash": { "type": "string", "pattern": "^[0-9a-fA-F]{64}$" },
				"force": { "type": "boolean", "default": false },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"role": { "type": "string", "maxLength": 64 },
				"app_settings": {
					"type": "object",
					"properties": {
						"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
						"event_subject": { "type": "string", "maxLength": 200 },
						"recording_dir": { "type": "string", "maxLength": 300 },
						"recording_format": { "type": "string", "enum": ["pcm_wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"] },
						"flac_level": { "type": "integer", "minimum": 0, "maximum": 8 },
						"mp3_quality": { "type": "integer", "minimum": 0, "maximum": 9 },
						"mp3_bitrate": { "type": "integer", "minimum": 16, "maximum": 320 },
						"allow_unknown_sources": { "type": "boolean" },
						"media_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 3600 },
						"ocs": { "type": "object" }
					}
				},
				"profiles": {
					"type": "array",
					"items": { "type": "object" }
				},
				"gateways": {
					"type": "array",
					"items": { "type": "object" }
				},
				"routes": {
					"type": "object"
				},
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["config_version", "config_hash", "app_settings", "profiles"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionFetchReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "type": "string", "enum": [ "request_fetch_config" ] },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"pod_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"node_id": { "type": "string", "maxLength": 128 },
				"role": { "type": "string", "maxLength": 64 },
				"ip_address": { "type": "string", "maxLength": 64 },
				"service_version": { "type": "string", "maxLength": 64 },
				"current_config_version": { "type": "integer", "minimum": 0 },
				"current_config_hash": { "type": "string", "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "pod_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionPushReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "type": "string", "enum": [ "request_push_config" ] },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"role": { "type": "string", "minLength": 1, "maxLength": 64 },
				"force": { "type": "boolean", "default": false },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionRollbackReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "type": "string", "enum": [ "request_rollback_config" ] },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"target_version": { "type": "integer", "minimum": 1 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "node_id", "target_version"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionNodeStatusReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "type": "string", "enum": [ "request_node_status" ] },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"role": { "type": "string", "minLength": 1, "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";
