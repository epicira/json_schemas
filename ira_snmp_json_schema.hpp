#pragma once

inline constexpr const char* C_SnmpConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
		"config_mode": {"type": "string", "enum": ["local", "central"], "default": "local"},
		"node_id": {"type": "string", "minLength": 1, "maxLength": 128},
		"role": {"type": "string", "minLength": 1, "maxLength": 128},
		"allow_cached_fallback": {"type": "boolean", "default": true},
		"central_fetch_timeout_seconds": {"type": "integer", "minimum": 1, "maximum": 120, "default": 10},
		"central_retry_interval_seconds": {"type": "integer", "minimum": 1, "maximum": 60, "default": 3},
		"snmp_bind_ip": {"type": "string", "minLength": 1, "maxLength": 64, "default": "0.0.0.0"},
		"snmp_port": {"type": "integer", "minimum": 1, "maximum": 65535, "default": 1161},
		"community": {"type": "string", "minLength": 1, "maxLength": 128, "default": "public"},
		"enterprise_oid": {"type": "string", "pattern": "^\\.?[0-9]+(\\.[0-9]+)+$", "default": "1.3.6.1.4.1.62999"},
		"sys_name": {"type": "string", "maxLength": 255},
		"sys_location": {"type": "string", "maxLength": 255, "default": "Customer Site"},
		"sys_contact": {"type": "string", "maxLength": 255, "default": "support@epicode.in"},
		"poll_interval_seconds": {"type": "integer", "minimum": 1, "maximum": 300, "default": 5},
		"metric_ttl_seconds": {"type": "integer", "minimum": 10, "maximum": 86400, "default": 600},
		"license_services": {
			"type": "array",
			"minItems": 1,
			"uniqueItems": true,
			"items": {"type": "string", "minLength": 1, "maxLength": 64}
		},
		"trap_receivers": {
			"type": "array",
			"items": {
				"type": "object",
				"properties": {
					"host": {"type": "string", "minLength": 1, "maxLength": 128},
					"port": {"type": "integer", "minimum": 1, "maximum": 65535, "default": 162},
					"community": {"type": "string", "minLength": 1, "maxLength": 128, "default": "public"},
					"enable": {"type": "boolean", "default": true}
				},
				"required": ["host"],
				"additionalProperties": false
			}
		},
		"thresholds": {
			"type": "object",
			"properties": {
				"license_warn_pct": {"type": "integer", "minimum": 1, "maximum": 100, "default": 85},
				"license_clear_pct": {"type": "integer", "minimum": 0, "maximum": 99, "default": 75},
				"mos_warn_x100": {"type": "integer", "minimum": 100, "maximum": 500, "default": 350},
				"mos_clear_x100": {"type": "integer", "minimum": 100, "maximum": 500, "default": 380}
			},
			"additionalProperties": false
		},
		"nats_subscriptions": {
			"type": "object",
			"properties": {
				"watch_errors": {"type": "boolean", "default": true},
				"watch_metrics": {"type": "boolean", "default": true},
				"watch_events": {"type": "boolean", "default": false},
				"pod_events": {"type": "boolean", "default": true},
				"extra_trap_subjects": {
					"type": "array",
					"uniqueItems": true,
					"items": {"type": "string", "minLength": 1, "maxLength": 256}
				}
			},
			"additionalProperties": false
		},
		"app_log_level": {"type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"]},
		"app_detailed_log": {"type": "boolean"},
		"enable_log": {"type": "boolean"},
		"log_days": {"type": "integer", "minimum": 1, "maximum": 365},
		"irawatch_subject": {"type": "string", "minLength": 1}
	},
	"additionalProperties": true
})";
