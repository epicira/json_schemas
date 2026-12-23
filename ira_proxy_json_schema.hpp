#pragma once
#include "ira_voip_json_schema.hpp"

// Schema for IraProxy routing rules (route, siprec, event, and reject actions only; no local media actions)
inline constexpr const char* C_ProxyDialPlanSchema = R"(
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
                        "match": {
                            "type": "object",
                            "properties": {
                                "destination": { "type": "string", "minLength": 1 },
                                "caller": { "type": "string", "minLength": 1 },
                                "tenant": { "type": "string", "minLength": 2, "maxLength": 50 },
                                "tenants": {
                                    "type": "array",
                                    "minItems": 1,
                                    "uniqueItems": true,
                                    "items": { "type": "string", "minLength": 2, "maxLength": 50 }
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
                                            "type": { "type": "string", "enum": ["set_tenant"] },
                                            "tenant_id": { "type": "string", "minLength": 2, "maxLength": 50 }
                                        },
                                        "required": ["type", "tenant_id"],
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
