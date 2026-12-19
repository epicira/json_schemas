#pragma once
#include "ira_voip_json_schema.hpp"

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
