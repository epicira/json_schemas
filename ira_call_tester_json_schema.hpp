#pragma once
#include "ira_voip_json_schema.hpp"

// IraCallTester configuration schema (same as C_ConfFileSchema, without OCS integration)
inline constexpr const char* C_CallTesterConfFileSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "tenant_id": false,
	  "ocs": false,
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

// IraCallTester dialplan schema (full local media & routing actions, without OCS)
inline constexpr const char* C_CallTesterDialPlanSchema = R"(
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
										"enum": ["route", "ringing", "answer", "sleep", "play", "reject", "hangup", "siprec", "event", "set_call_param", "record", "cndr"]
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

inline constexpr const char* C_DummyMakeCallSchema = R"(
{
	"$schema": "http://json-schema.org/draft-07/schema#",
	"type": "object",
	"properties": {
	  "event_name": { "const": "request_make_call" },
	  "event_data": {"type": "object",
			"properties": {
			  "call_uuid": {"type": "string", "pattern": "^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$"},
			  "gateway": {"type": "string", "minLength": 2, "maxLength": 60},
			  "campaign": {"type": "string", "minLength": 2, "maxLength": 60},
			  "tenant_id": {"type": "string" , "minLength": 2, "maxLength": 50},
			  "to_number": {"type": "string", "minLength": 3, "maxLength": 25},
			  "from_number": {"type": "string", "maxLength": 25},
			  "effective_caller_id_number": {"type": "string", "maxLength": 64},
			  "effective_caller_id_name": {"type": "string", "maxLength": 64},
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
	  "event_name": { "const": "request_start_load_test_call" },
	  "event_data": {"type": "object",
			"properties": {
			  "test_name": {"type": "string", "minLength": 2, "maxLength": 60},
			  "tenant_id": {"type": "string", "minLength": 2, "maxLength": 50},
			  "gateways": {"type": "string", "minLength": 2, "maxLength": 60},
			  "to_number_range": {"type": "string",  "pattern": "^[0-9]{10}-[0-9]{10}$"},
			  "from_number_range": {"type": "string", "pattern": "^[0-9]{10}-[0-9]{10}$"},
			  "profile_name": {"type": "string", "minLength": 1, "maxLength": 64},
			  "concurrent_calls": {"type": "integer", "minimum": 1, "maximum": 10000},
			  "call_params": {"type": "object"},
			  "calls_per_second": {"type": "integer", "minimum": 1, "maximum": 1000}
			},
			"required": [ "tenant_id", "gateways", "to_number_range","concurrent_calls","calls_per_second","from_number_range", "profile_name", "test_name" ],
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
	  "event_name": { "const": "request_manage_load_test_call" },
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
