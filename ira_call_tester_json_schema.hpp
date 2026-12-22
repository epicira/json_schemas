#pragma once
#include "ira_voip_json_schema.hpp"

// IraCallTester configuration schema (same as C_ConfFileSchema, without OCS integration)
inline constexpr const char* C_CallTesterConfFileSchema = R"(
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
	"not": {
		"anyOf": [
			{ "required": [ "ocs" ] },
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
			"required": [ "tenant_id", "profiles" ]
		}
	]
})";

// IraCallTester dialplan schema (full local media & routing actions, without OCS)
inline constexpr const char* C_CallTesterDialPlanSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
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

inline constexpr const char* C_DummyMakeCallSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_make_call"] },
	  "event_data": {"type": "object",
			"properties": {
			  "call_uuid": {"type": "string", "pattern": "^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$"},
			  "gateway": {"type": "string", "minLength": 2, "maxLength": 60},
			  "campaign": {"type": "string", "minLength": 2, "maxLength": 60},
			  "tenant_id": {"type": "string" , "minLength": 2, "maxLength": 20},
			  "to_number": {"type": "string", "minLength": 3, "maxLength": 25},
			  "from_number": {"type": "string", "maxLength": 25},
			  "profile_name": {"type": "string", "minLength": 1, "maxLength": 64},
			  "call_params": {"type": "object"},
			  "event_subject": {"type": "string", "minLength": 2, "maxLength": 50}
			},
			"required": [ "call_uuid", "gateway", "to_number", "tenant_id","event_subject","from_number", "profile_name" ],
			"additionalProperties": true
		}
	},
	"required": [ "event_name", "event_data"]
})";

inline constexpr const char* C_StartLoadTestCallSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_start_load_test_call"] },
	  "event_data": {"type": "object",
			"properties": {
			  "test_name": {"type": "string", "minLength": 2, "maxLength": 60},
			  "gateways": {"type": "string", "minLength": 2, "maxLength": 60},
			  "to_number_range": {"type": "string",  "pattern": "^[0-9]{10}-[0-9]{10}$"},
			  "from_number_range": {"type": "string", "pattern": "^[0-9]{10}-[0-9]{10}$"},
			  "profile_name": {"type": "string", "minLength": 1, "maxLength": 64},
			  "concurrent_calls": {"type": "integer", "minimum": 1, "maximum": 10000},
			  "call_params": {"type": "object"},
			  "calls_per_second": {"type": "integer", "minimum": 1, "maximum": 1000}
			},
			"required": [ "gateways", "to_number_range","concurrent_calls","calls_per_second","from_number_range", "profile_name", "test_name" ],
			"additionalProperties": true
		}
	},
	"required": [ "event_name", "event_data"]
})";

inline constexpr const char* C_ManageLoadTestCallSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": {"type": "string", "enum": ["request_manage_load_test_call"] },
	  "event_data": {"type": "object",
			"properties": {
			  "test_name": {"type": "string", "minLength": 2, "maxLength": 60},
			  "action": {"type": "string", "enum": ["stop_dial","drop_all","stop_and_drop_all"], "default": "stop_dial"}
			},
			"required": [ "test_name", "action" ],
			"additionalProperties": true
		}
	},
	"required": [ "event_name", "event_data"]
})";
