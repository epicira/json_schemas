#pragma once
#include "ira_voip_json_schema.hpp"

// Schema for IraProxy routing rules (route & reject only; no local media actions)
inline constexpr const char* C_ProxyDialPlanSchema = R"(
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
                    "oneOf": [
                        {
                            "type": "object",
                            "properties": {
                                "name": { "type": "string", "minLength": 1 },
                                "enabled": { "type": "boolean", "default": true },
                                "match": {
                                    "type": "object",
                                    "properties": {
                                        "destination": { "type": "string", "minLength": 1 },
                                        "caller": { "type": "string", "minLength": 1 }
                                    },
                                    "required": ["destination"],
                                    "additionalProperties": false
                                },
                                "gateways": {
                                    "type": "array",
                                    "minItems": 1,
                                    "items": { "type": "string", "minLength": 1 }
                                }
                            },
                            "required": ["name", "match", "gateways"],
                            "additionalProperties": false
                        },
                        {
                            "type": "object",
                            "properties": {
                                "name": { "type": "string", "minLength": 1 },
                                "enabled": { "type": "boolean", "default": true },
                                "match": {
                                    "type": "object",
                                    "properties": {
                                        "destination": { "type": "string", "minLength": 1 },
                                        "caller": { "type": "string", "minLength": 1 }
                                    },
                                    "required": ["destination"],
                                    "additionalProperties": false
                                },
                                "route_registered": { "type": "boolean", "const": true },
                                "target_profile": { "type": "string", "minLength": 1 }
                            },
                            "required": ["name", "match", "route_registered"],
                            "additionalProperties": false
                        },
                        {
                            "type": "object",
                            "properties": {
                                "name": { "type": "string", "minLength": 1 },
                                "enabled": { "type": "boolean", "default": true },
                                "match": {
                                    "type": "object",
                                    "properties": {
                                        "destination": { "type": "string", "minLength": 1 },
                                        "caller": { "type": "string", "minLength": 1 }
                                    },
                                    "required": ["destination"],
                                    "additionalProperties": false
                                },
                                "actions": {
                                    "type": "array",
                                    "minItems": 1,
                                    "maxItems": 1,
                                    "items": {
                                        "type": "object",
                                        "properties": {
                                            "type": { "type": "string", "enum": ["reject"] },
                                            "code": { "type": "integer", "minimum": 300, "maximum": 699, "default": 480 }
                                        },
                                        "required": ["type"],
                                        "additionalProperties": false
                                    }
                                }
                            },
                            "required": ["name", "match", "actions"],
                            "additionalProperties": false
                        }
                    ]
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
                "gateways": ["carrier_b", "carrier_c"]
            },
            {
                "name": "route_to_phones",
                "enabled": true,
                "match": {
                    "destination": "^10\\d{2}$"
                },
                "route_registered": true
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
