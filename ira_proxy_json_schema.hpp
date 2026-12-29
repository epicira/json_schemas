#pragma once
#include "ira_voip_json_schema.hpp"

// Schema for IraProxy routing rules (route, siprec, event, and reject actions only; no local media actions)
inline constexpr const char* C_ProxyDialPlanSchema = R"(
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
                                        "enum": ["route", "siprec", "event", "set_call_param", "record", "ocs", "reject", "cndr"]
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

inline constexpr const char* C_ProxyDialPlanExample = R"(
{
    "profiles": {
        "common": [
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
                "name": "reject_blocked",
                "enabled": true,
                "match": {
                    "destination": "^4860$"
                },
                "actions": [
                    { "type": "reject", "code": 486 }
                ]
            }
        ]
    }
})";
