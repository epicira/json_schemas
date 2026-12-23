#pragma once

inline constexpr const char* C_TapConfFileSchema = R"(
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
		"eventlog_level": {"type": "string", "enum": ["debug", "info", "warn", "err", "critical", "trace", "off"], "default": "off"},
		"eventlog_max_size_mb": {"type": "integer", "minimum": 1, "maximum": 1000, "default": 50},
		"eventlog_max_files": {"type": "integer", "minimum": 1, "maximum": 100, "default": 5},
		"event_subject": {"type": "string", "minLength": 5},
		"recording_dir": {"type": "string", "minLength": 1, "maxLength": 300},
		"recording_format": {
			"type": "string",
			"enum": ["pcm_wav", "ulaw_wav", "alaw_wav", "g722_wav", "flac", "mp3"],
			"default": "pcm_wav"
		},
		"flac_level": {"type": "integer", "minimum": 0, "maximum": 8, "default": 5},
		"mp3_quality": {"type": "integer", "minimum": 0, "maximum": 9, "default": 5},
		"mp3_bitrate": {"type": "integer", "minimum": 16, "maximum": 320, "default": 64},
		"media_timeout_seconds": {"type": "integer", "minimum": 0, "maximum": 3600, "default": 30},
		"media_threads": {"type": "integer", "minimum": 0, "maximum": 64, "default": 0},
		"profiles": {
			"type": "array",
			"minItems": 1,
			"uniqueItems": true,
			"items": {
				"type": "object",
				"properties": {
					"name": {"type": "string", "minLength": 1},
					"enable": {"type": "boolean"},
					"max_channels": {"type": "integer", "minimum": 10, "maximum": 25000, "default": 5000},
					"proxy_host": {"type": "string", "minLength": 7, "maxLength": 50},
					"contact_host": {"type": "string", "minLength": 7, "maxLength": 50},
					"tls_cert_dir": {"type": "string", "minLength": 2, "maxLength": 200},
					"tls_password": {"type": "string", "minLength": 2, "maxLength": 100},
					"proxy_sip_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5060},
					"proxy_tls_port": {"type": "integer", "minimum": 1024, "maximum": 65535, "default": 5061},
					"enable_reinvite": {"type": "boolean", "default": true},
					"media_ip": {"type": "string", "minLength": 2, "maxLength": 50},
					"media_public_ip": {"type": "string", "minLength": 2, "maxLength": 50},
					"rtp_port_min": {"type": "integer", "minimum": 1024, "maximum": 65534, "default": 16000},
					"rtp_port_max": {"type": "integer", "minimum": 1025, "maximum": 65535, "default": 45999},
					"sip_shards": {"type": "integer", "minimum": 0, "maximum": 64, "default": 0},
					"enable_sip_logging": {"type": "boolean", "default": false},
					"allowed_sources": {
						"type": "array",
						"uniqueItems": true,
						"items": {"type": "string", "minLength": 2, "maxLength": 50}
					}
				},
				"required": ["name", "proxy_host", "proxy_sip_port"],
				"additionalProperties": false
			}
		}
	},
	"not": {
		"anyOf": [
			{"required": ["tenant_id"]},
			{"required": ["gateway_dir"]},
			{"required": ["routing_rules_filename"]},
			{"required": ["cluster"]}
		]
	},
	"oneOf": [
		{
			"properties": { "config_mode": { "enum": ["central"] } },
			"required": ["config_mode"]
		},
		{
			"properties": { "config_mode": { "enum": ["local"] } },
			"required": ["recording_dir", "profiles"]
		}
	]
})";
