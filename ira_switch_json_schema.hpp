#pragma once
#include "ira_voip_json_schema.hpp"

// IraSwitch is the primary PBX / telephony switch inheriting all IraVoip
// configuration and dialplan capabilities (including local media IVR, B2BUA
// routing, SIPREC SRC, local recording, NATS events, and CGRateS OCS).
// SIPREC SRS (Session Recording Server) is intentionally not part of IraSwitch.
inline constexpr const char* C_SwitchConfFileSchema = C_ConfFileSchema;
inline constexpr const char* C_SwitchDialPlanSchema = C_DialPlanSchema;

inline constexpr const char* C_SwitchDialPlanExample = R"(
{
	"profiles": {
		"internal": [
			{
				"name": "internal_extensions",
				"enabled": true,
				"match": {
					"destination": "^10\\d{2}$"
				},
				"actions": [
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup"] },
					{ "type": "route", "target": "extension" }
				]
			},
			{
				"name": "ivr_auto_attendant",
				"enabled": true,
				"match": {
					"destination": "^5000$"
				},
				"actions": [
					{ "type": "ringing" },
					{ "type": "sleep", "duration_ms": 500 },
					{ "type": "answer" },
					{ "type": "play", "file": "/var/lib/iravoice/audio/welcome.wav", "duration_seconds": 30 },
					{ "type": "hangup", "code": 200 }
				]
			},
			{
				"name": "pstn_outbound_with_ocs",
				"enabled": true,
				"match": {
					"destination": "^9(\\d+)$"
				},
				"actions": [
					{ "type": "ocs", "enable": true, "request_type": "*prepaid", "get_routes": true },
					{ "type": "event", "events": ["bridging", "ringing", "answered", "hangup"] },
					{ "type": "siprec", "gateways": ["iratap_srs"], "stream_leg": "both", "trigger": "answered" },
					{ "type": "route", "target": "gateway", "gateways": ["carrier_a", "carrier_b"] }
				]
			}
		]
	}
})";
