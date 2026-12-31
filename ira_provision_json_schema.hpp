#pragma once

inline constexpr const char* C_ProvisionServerConfSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"server_id": { "type": "string", "minLength": 1, "maxLength": 128 },
		"http": {
			"type": "object",
			"properties": {
				"bind_ip": { "type": "string", "minLength": 1, "maxLength": 255, "default": "0.0.0.0" },
				"port": { "type": "integer", "minimum": 0, "maximum": 65535, "default": 8443 },
				"worker_threads": { "type": "integer", "minimum": 1, "maximum": 64, "default": 8 }
			},
			"additionalProperties": false
		},
		"bind_host": { "type": "string", "minLength": 1, "maxLength": 255, "default": "0.0.0.0" },
		"port": { "type": "integer", "minimum": 0, "maximum": 65535, "default": 8443 },
		"worker_threads": { "type": "integer", "minimum": 1, "maximum": 64, "default": 8 },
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
				"pool_size": { "type": "integer", "minimum": 1, "maximum": 64, "default": 8 },
				"application_name": { "type": "string", "minLength": 1, "maxLength": 64, "default": "IraProvisionServer" }
			},
			"required": ["host", "database", "user"],
			"additionalProperties": false
		},
		"tls": {
			"type": "object",
			"properties": {
				"enabled": { "type": "boolean", "default": true },
				"enable": { "type": "boolean", "default": true },
				"cert_file": { "type": "string", "maxLength": 512 },
				"key_file": { "type": "string", "maxLength": 512 },
				"ca_file": { "type": "string", "maxLength": 512 },
				"require_client_cert": { "type": "boolean", "default": false }
			},
			"if": {
				"properties": { "require_client_cert": { "const": true } },
				"required": ["require_client_cert"]
			},
			"then": {
				"required": ["ca_file"],
				"properties": { "ca_file": { "minLength": 1 } }
			},
			"additionalProperties": false
		},
		"auth": {
			"type": "object",
			"properties": {
				"portal_tokens": {
					"type": "array",
					"items": {
						"type": "object",
						"properties": {
							"name": { "type": "string", "minLength": 1, "maxLength": 64 },
							"token": { "type": "string", "minLength": 16, "maxLength": 256 },
							"token_sha256": { "type": "string", "pattern": "^[0-9a-fA-F]{64}$" },
							"role": { "type": "string", "enum": ["admin", "readonly"], "default": "admin" },
							"allowed_clusters": {
								"type": "array",
								"items": { "type": "string", "minLength": 1, "maxLength": 64 },
								"uniqueItems": true
							}
						},
						"required": ["name"],
						"oneOf": [
							{ "required": ["token"] },
							{ "required": ["token_sha256"] }
						],
						"additionalProperties": false
					}
				},
				"cluster_tokens": {
					"type": "object",
					"additionalProperties": { "type": "string", "minLength": 16, "maxLength": 256 }
				},
				"allow_cidrs": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				}
			},
			"additionalProperties": false
		},
		"auto_migrate": { "type": "boolean", "default": true },
		"listen_notify_enabled": { "type": "boolean", "default": true },
		"listen_channel": { "type": "string", "minLength": 1, "maxLength": 63, "default": "ira_provision_changes" },
		"notify_debounce_ms": { "type": "integer", "minimum": 50, "maximum": 30000, "default": 500 },
		"reconcile_interval_seconds": { "type": "integer", "minimum": 0, "maximum": 3600, "default": 30 },
		"agent_long_poll_seconds": { "type": "integer", "minimum": 1, "maximum": 120, "default": 25 },
		"dispatch_lease_seconds": { "type": "integer", "minimum": 5, "maximum": 600, "default": 30 },
		"dispatch_result_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 120000, "default": 10000 },
		"push_wait_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 120000, "default": 15000 },
		"agent_poll_max_seconds": { "type": "integer", "minimum": 1, "maximum": 120, "default": 55 },
		"auto_push_on_change": { "type": "boolean", "default": true },
		"logging": {
			"type": "object",
			"properties": {
				"level": { "type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"], "default": "info" },
				"max_size_mb": { "type": "integer", "minimum": 1, "maximum": 1024, "default": 10 },
				"max_files": { "type": "integer", "minimum": 1, "maximum": 100, "default": 5 }
			},
			"additionalProperties": false
		},
		"eventlog_level": { "type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"], "default": "info" }
	},
	"required": ["postgres"],
	"additionalProperties": false
})";

inline constexpr const char* C_ProvisionAgentConfSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"servers": {
			"type": "array",
			"minItems": 1,
			"maxItems": 16,
			"items": {
				"type": "string",
				"minLength": 8,
				"maxLength": 512,
				"pattern": "^https?://[^\\s]+$"
			},
			"uniqueItems": true
		},
		"agent_token": { "type": "string", "minLength": 16, "maxLength": 256 },
		"agent_id": { "type": "string", "maxLength": 128 },
		"tls": {
			"type": "object",
			"properties": {
				"verify_peer": { "type": "boolean", "default": true },
				"ca_file": { "type": "string", "maxLength": 512 },
				"client_cert_file": { "type": "string", "maxLength": 512 },
				"client_key_file": { "type": "string", "maxLength": 512 }
			},
			"additionalProperties": false
		},
		"cache": {
			"type": "object",
			"properties": {
				"enabled": { "type": "boolean", "default": true },
				"enable": { "type": "boolean", "default": true },
				"directory": { "type": "string", "maxLength": 512 },
				"max_age_seconds": { "type": "integer", "minimum": 0, "maximum": 31536000, "default": 0 },
				"warmup_on_start": { "type": "boolean", "default": true }
			},
			"additionalProperties": false
		},
		"connect_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 60000, "default": 5000 },
		"request_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 120000, "default": 15000 },
		"long_poll_seconds": { "type": "integer", "minimum": 1, "maximum": 55, "default": 25 },
		"poll_wait_seconds": { "type": "integer", "minimum": 1, "maximum": 55, "default": 25 },
		"poll_reconnect_backoff_ms": { "type": "integer", "minimum": 100, "maximum": 300000, "default": 2000 },
		"reconnect_backoff_min_ms": { "type": "integer", "minimum": 100, "maximum": 30000, "default": 1000 },
		"reconnect_backoff_max_ms": { "type": "integer", "minimum": 500, "maximum": 300000, "default": 30000 },
		"push_timeout_ms": { "type": "integer", "minimum": 500, "maximum": 60000, "default": 5000 },
		"push_retry_count": { "type": "integer", "minimum": 0, "maximum": 10, "default": 2 },
		"push_retry_backoff_ms": { "type": "integer", "minimum": 100, "maximum": 30000, "default": 1000 },
		"eventlog_level": { "type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"], "default": "info" }
	},
	"required": ["servers", "agent_token"],
	"additionalProperties": false
})";

inline constexpr const char* C_ApplyConfigSnapshotSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_apply_config_snapshot" },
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
						"tenant_id": false,
						"event_subject": { "type": "string", "maxLength": 200 },
						"recording_dir": { "type": "string", "maxLength": 300 },
						"recording_format": { "type": "string", "enum": ["pcm_wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"] },
						"flac_level": { "type": "integer", "minimum": 0, "maximum": 8 },
						"mp3_quality": { "type": "integer", "minimum": 0, "maximum": 9 },
						"mp3_bitrate": { "type": "integer", "minimum": 16, "maximum": 320 },
						"allow_unknown_sources": { "type": "boolean" },
						"media_timeout_seconds": { "type": "integer", "minimum": 0, "maximum": 3600 },
						"ocs": { "type": "object" },
						"cluster": { "type": "object" },
						"hunt_groups": { "type": "object" },
						"moh": { "type": "object" },
						"conferences": { "type": "object" }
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
				"tenants": {
					"type": "array",
					"items": { "type": "object" }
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
		"event_name": { "const": "request_fetch_config" },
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
		"event_name": { "const": "request_push_config" },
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
		"event_name": { "const": "request_rollback_config" },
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
		"event_name": { "const": "request_node_status" },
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

// =============================================================================
// Central-Mode Configuration CRUD & List Request Schemas
// =============================================================================

inline constexpr const char* C_ProvisionUpsertRoleReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_role" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"description": { "type": "string", "maxLength": 500 },
				"app_settings": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "role_name", "app_settings"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteRoleReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_role" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "role_name"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListRolesReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_roles" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertNodeReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_node" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"role_name": { "type": "string", "maxLength": 64 },
				"ip_address": { "type": "string", "maxLength": 64 },
				"hostname": { "type": "string", "maxLength": 255 },
				"enabled": { "type": "boolean", "default": true },
				"app_settings_override": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "node_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteNodeReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_node" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "node_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListNodesReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_nodes" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester", "irasnmp" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertProfileReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_profile" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"enabled": { "type": "boolean", "default": true },
				"config": {
					"type": "object",
					"not": {
						"anyOf": [
							{ "required": [ "cndr" ] },
							{ "required": [ "sip_cid_type" ] },
							{ "required": [ "cid_type" ] },
							{ "required": [ "cid-type" ] }
						]
					}
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "profile_name", "config"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteProfileReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_profile" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "profile_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListProfilesReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_profiles" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertGatewayReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_gateway" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"gateway_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"enabled": { "type": "boolean", "default": true },
				"config": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "gateway_name", "config"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteGatewayReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_gateway" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"gateway_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "gateway_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListGatewaysReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_gateways" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertRuleReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_rule" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"rule_name": { "type": "string", "minLength": 1, "maxLength": 128 },
				"rule_order": { "type": "integer", "minimum": 0, "default": 100 },
				"enabled": { "type": "boolean", "default": true },
				"rule": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "profile_name", "rule_name", "rule"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteRuleReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_rule" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"rule_name": { "type": "string", "minLength": 1, "maxLength": 128 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "profile_name", "rule_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListRulesReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_rules" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertExtensionReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_extension" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
				"enabled": { "type": "boolean", "default": true },
				"auth_username": { "type": "string", "maxLength": 128 },
				"password": { "type": "string", "maxLength": 128 },
				"display_name": { "type": "string", "maxLength": 128, "pattern": "^[^\\r\\n]*$" },
				"email": {
					"type": "string",
					"maxLength": 256,
					"oneOf": [
						{ "const": "" },
						{ "format": "email" }
					]
				},
				"allow_cidrs": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				},
				"deny_cidrs": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				},
				"voicemail": {
					"type": "object",
					"properties": {
						"enable": { "type": "boolean" },
						"pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
						"max_messages": { "type": "integer", "minimum": 1, "maximum": 1000 },
						"max_duration_sec": { "type": "integer", "minimum": 10, "maximum": 3600 },
						"greeting_file": { "type": "string", "maxLength": 256 }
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
								"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
								"ring_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 120, "default": 25 },
								"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
						"when_unreachable": {
							"type": "object",
							"properties": {
								"enable": { "type": "boolean", "default": false },
								"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "extension"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteExtensionReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_extension" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "extension"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListExtensionsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_extensions" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionBatchUpsertExtensionsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_batch_upsert_extensions" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"replace_existing": { "type": "boolean", "default": false },
				"extensions": {
					"type": "array",
					"minItems": 1,
					"maxItems": 2000,
					"items": {
						"type": "object",
						"properties": {
							"extension": { "type": "string", "minLength": 1, "maxLength": 64 },
							"enabled": { "type": "boolean", "default": true },
							"auth_username": { "type": "string", "maxLength": 128 },
							"password": { "type": "string", "maxLength": 128 },
							"display_name": { "type": "string", "maxLength": 128, "pattern": "^[^\\r\\n]*$" },
							"email": {
								"type": "string",
								"maxLength": 256,
								"oneOf": [
									{ "const": "" },
									{ "format": "email" }
								]
							},
							"allow_cidrs": {
								"type": "array",
								"items": { "type": "string", "minLength": 1, "maxLength": 64 },
								"uniqueItems": true
							},
							"deny_cidrs": {
								"type": "array",
								"items": { "type": "string", "minLength": 1, "maxLength": 64 },
								"uniqueItems": true
							},
							"voicemail": {
								"type": "object",
								"properties": {
									"enable": { "type": "boolean" },
									"pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
									"max_messages": { "type": "integer", "minimum": 1, "maximum": 1000 },
									"max_duration_sec": { "type": "integer", "minimum": 10, "maximum": 3600 },
									"greeting_file": { "type": "string", "maxLength": 256 }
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
											"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
											"ring_timeout_seconds": { "type": "integer", "minimum": 5, "maximum": 120, "default": 25 },
											"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
									"when_unreachable": {
										"type": "object",
										"properties": {
											"enable": { "type": "boolean", "default": false },
											"target": { "type": "string", "enum": [ "voicemail", "number" ], "default": "voicemail" },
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
						"required": ["extension"],
						"additionalProperties": false
					}
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "extensions"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionBatchDeleteExtensionsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_batch_delete_extensions" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"extensions": {
					"type": "array",
					"minItems": 1,
					"maxItems": 2000,
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "extensions"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertExtensionRangeReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_extension_range" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"start": { "type": "string", "pattern": "^[0-9]{1,18}$" },
				"end": { "type": "string", "pattern": "^[0-9]{1,18}$" },
				"enabled": { "type": "boolean", "default": true },
				"password": { "type": "string", "maxLength": 128 },
				"allow_cidrs": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				},
				"deny_cidrs": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 64 },
					"uniqueItems": true
				},
				"voicemail": {
					"type": "object",
					"properties": {
						"enable": { "type": "boolean" },
						"pin": { "type": "string", "pattern": "^[0-9]{0,16}$" },
						"max_messages": { "type": "integer", "minimum": 1, "maximum": 1000 },
						"max_duration_sec": { "type": "integer", "minimum": 10, "maximum": 3600 },
						"greeting_file": { "type": "string", "maxLength": 256 }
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
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "start", "end"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteExtensionRangeReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_extension_range" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"start": { "type": "string", "pattern": "^[0-9]{1,18}$" },
				"end": { "type": "string", "pattern": "^[0-9]{1,18}$" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "start", "end"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListExtensionRangesReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_extension_ranges" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"profile_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertTenantReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_tenant" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"enabled": { "type": "boolean", "default": true },
				"config": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "config"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteTenantReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_tenant" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListTenantsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_tenants" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iratap", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertNumberListReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_number_list" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"list_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"description": { "type": "string", "maxLength": 500 },
				"enabled": { "type": "boolean", "default": true },
				"entries": {
					"type": "array",
					"items": { "type": "string", "minLength": 1, "maxLength": 128 }
				},
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "list_name", "entries"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteNumberListReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_number_list" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"list_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "list_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListNumberListsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_number_lists" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraproxy", "iraswitch", "iracalltester" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "maxLength": 50 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertHuntGroupReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_hunt_group" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"group_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"enabled": { "type": "boolean", "default": true },
				"config": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "group_name", "config"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteHuntGroupReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_hunt_group" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"group_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "group_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListHuntGroupsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_hunt_groups" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "maxLength": 50 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertConferenceRoomReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_conference_room" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"room_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"enabled": { "type": "boolean", "default": true },
				"config": { "type": "object" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "room_name", "config"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteConferenceRoomReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_conference_room" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 },
				"room_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_-]{1,64}$" },
				"actor": { "type": "string", "maxLength": 128 },
				"change_reason": { "type": "string", "maxLength": 500 },
				"idempotency_key": { "type": "string", "minLength": 1, "maxLength": 128 },
				"dry_run": { "type": "boolean", "default": false },
				"push_immediately": { "type": "boolean", "default": false },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id", "tenant_id", "room_name"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListConferenceRoomsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_conference_rooms" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "enum": [ "iraswitch" ] },
				"role_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"tenant_id": { "type": "string", "maxLength": 50 },
				"reply_subject": { "type": "string", "minLength": 2 }
			},
			"required": ["cluster_id", "service_id"],
			"oneOf": [
				{ "required": ["role_name"] },
				{ "required": ["node_id"] }
			],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

// =============================================================================
// Multi-Cluster Administration, Credentials, Revisions & Audit Schemas
// =============================================================================

inline constexpr const char* C_ProvisionListClustersReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_clusters" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "maxLength": 64 },
				"active_window_seconds": { "type": "integer", "minimum": 5, "maximum": 3600, "default": 90 }
			},
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionUpsertClusterCredReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_upsert_cluster_credential" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"credential_name": { "type": "string", "minLength": 1, "maxLength": 64, "pattern": "^[A-Za-z0-9_.-]{1,64}$" },
				"token": { "type": "string", "minLength": 16, "maxLength": 256 },
				"description": { "type": "string", "maxLength": 500 },
				"enabled": { "type": "boolean", "default": true },
				"actor": { "type": "string", "maxLength": 128 }
			},
			"required": ["cluster_id", "credential_name"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionDeleteClusterCredReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_delete_cluster_credential" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"credential_name": { "type": "string", "minLength": 1, "maxLength": 64 },
				"actor": { "type": "string", "maxLength": 128 }
			},
			"required": ["cluster_id", "credential_name"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListClusterCredsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_cluster_credentials" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListRevisionsReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_revisions" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"node_id": { "type": "string", "minLength": 1, "maxLength": 128 },
				"limit": { "type": "integer", "minimum": 1, "maximum": 500, "default": 50 }
			},
			"required": ["cluster_id", "service_id", "node_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";

inline constexpr const char* C_ProvisionListAuditLogReqSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"event_name": { "const": "request_list_audit_log" },
		"event_data": {
			"type": "object",
			"properties": {
				"cluster_id": { "type": "string", "minLength": 1, "maxLength": 64 },
				"service_id": { "type": "string", "maxLength": 64 },
				"node_id": { "type": "string", "maxLength": 128 },
				"limit": { "type": "integer", "minimum": 1, "maximum": 500, "default": 100 }
			},
			"required": ["cluster_id"],
			"additionalProperties": false
		}
	},
	"required": ["event_name", "event_data"]
})";
