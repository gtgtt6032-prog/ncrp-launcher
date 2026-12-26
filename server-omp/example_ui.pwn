// ============================================================================
// example_ui.pwn — Sample open.mp Filterscript for the Custom Android Launcher
//
// Commands to test in-game:
//   /loginui  -> Opens FiveM-style Login modal
//   /barber   -> Opens Hair / Skin / Style shop UI (changes player skin)
//   /cars     -> Opens Vehicle Dealership UI (spawns selected car)
//   /notify   -> Shows non-blocking toast notification overlay
//   /closeui  -> Closes the active WebView UI
// ============================================================================

#define FILTERSCRIPT

#include <open.mp>
#include <Pawn.RakNet>
#include "custom_ui.inc"

public OnFilterScriptInit()
{
    print("[CustomUI] Example filterscript loaded (open.mp + Android WebView Bridge v1).");
    return 1;
}

public OnPlayerCustomUIReady(playerid, protocolVersion)
{
    new msg[128];
    format(msg, sizeof(msg), "[CustomUI] Connected with custom Android launcher (protocol v%d).", protocolVersion);
    SendClientMessage(playerid, 0x38BDF8FF, msg);
    UI_Notify(playerid, "Welcome! Custom UI bridge is active.", "success", 4000);
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/loginui", true))
    {
        if (!UI_IsPlayerSupported(playerid))
            return SendClientMessage(playerid, 0xFF6B6BFF, "You need the custom Android launcher APK to use this UI.");

        new name[MAX_PLAYER_NAME];
        GetPlayerName(playerid, name, sizeof(name));
        new json[128];
        format(json, sizeof(json), "{\"username\":\"%s\",\"server\":\"NEON CITY ROLE PLAY\"}", name);
        UI_Open(playerid, "local://index.html", true);
        UI_Emit(playerid, "login_open", json);
        return 1;
    }

    if (!strcmp(cmdtext, "/barber", true))
    {
        if (!UI_IsPlayerSupported(playerid))
            return SendClientMessage(playerid, 0xFF6B6BFF, "You need the custom Android launcher APK to use this UI.");

        UI_Open(playerid, "local://index.html", true);
        UI_Emit(playerid, "barber_open",
            "{\"title\":\"Style & Skin Shop\",\"items\":[" \
            "{\"id\":299,\"name\":\"Street Hoodie\",\"price\":250}," \
            "{\"id\":170,\"name\":\"Casual Jacket\",\"price\":400}," \
            "{\"id\":186,\"name\":\"Formal Suit\",\"price\":850}," \
            "{\"id\":294,\"name\":\"Classic RP Look\",\"price\":600}]}");
        return 1;
    }

    if (!strcmp(cmdtext, "/cars", true))
    {
        if (!UI_IsPlayerSupported(playerid))
            return SendClientMessage(playerid, 0xFF6B6BFF, "You need the custom Android launcher APK to use this UI.");

        UI_Open(playerid, "local://index.html", true);
        UI_Emit(playerid, "vehicle_shop_open",
            "{\"title\":\"Vehicle Showroom\",\"items\":[" \
            "{\"id\":411,\"name\":\"Infernus GT\",\"price\":120000}," \
            "{\"id\":560,\"name\":\"Sultan Sport\",\"price\":45000}," \
            "{\"id\":451,\"name\":\"Turismo Evo\",\"price\":95000}," \
            "{\"id\":522,\"name\":\"NRG-500 Bike\",\"price\":28000}]}");
        return 1;
    }

    if (!strcmp(cmdtext, "/notify", true))
    {
        UI_Open(playerid, "local://index.html", false); // click-through overlay
        UI_Notify(playerid, "Server bonus received: $5,000!", "success", 3500);
        return 1;
    }

    if (!strcmp(cmdtext, "/closeui", true))
    {
        UI_Close(playerid);
        return 1;
    }
    return 0;
}

public OnPlayerCustomUIEvent(playerid, const event[], const payload[])
{
    if (!strcmp(event, "__ui_close__", true))
    {
        return 1;
    }

    if (!strcmp(event, "auth_login", true))
    {
        // Parse password in your real gamemode using pawn-json / sscanf
        UI_Close(playerid);
        UI_Notify(playerid, "Login request received by open.mp server!", "success", 3000);
        printf("[CustomUI] auth_login from %d: %s", playerid, payload);
        return 1;
    }

    if (!strcmp(event, "barber_buy", true))
    {
        // Expects payload like {"id":299}
        new pos = strfind(payload, "\"id\":");
        if (pos != -1)
        {
            new skinId = strval(payload[pos + 5]);
            if (skinId >= 0 && skinId <= 311)
            {
                SetPlayerSkin(playerid, skinId);
                UI_Close(playerid);
                UI_Notify(playerid, "Skin / style updated!", "success", 3000);
            }
        }
        return 1;
    }

    if (!strcmp(event, "vehicle_buy", true))
    {
        // Expects payload like {"id":411}
        new pos = strfind(payload, "\"id\":");
        if (pos != -1)
        {
            new modelId = strval(payload[pos + 5]);
            if (modelId >= 400 && modelId <= 611)
            {
                new Float:x, Float:y, Float:z, Float:a;
                GetPlayerPos(playerid, x, y, z);
                GetPlayerFacingAngle(playerid, a);
                new veh = CreateVehicle(modelId, x + 2.5, y, z, a, -1, -1, 600);
                PutPlayerInVehicle(playerid, veh, 0);
                UI_Close(playerid);
                UI_Notify(playerid, "Vehicle delivered!", "success", 3000);
            }
        }
        return 1;
    }
    return 1;
}
