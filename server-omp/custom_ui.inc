// ============================================================================
// custom_ui.inc — open.mp / SA-MP Mobile Custom WebView (CEF-style) UI Bridge
// Requires: Pawn.RakNet (open.mp compatible build)
//
// Packet ID: 251 (ID_CUSTOM_RPC)
// Sub-IDs:
//   0x80 = Server -> Client: Open UI (url:u16+str, interactive:u8)
//   0x81 = Server -> Client: Close UI
//   0x82 = Server -> Client: Emit JS Event (event:u16+str, json:u16+str)
//   0x83 = Server -> Client: Execute JS (code:u16+str)
//   0x84 = Client -> Server: UI Event Response (event:u16+str, json:u16+str)
//   0x85 = Client -> Server: Client Hello (protocolVersion:u16)
// ============================================================================

#if defined _CUSTOM_UI_INC_
    #endinput
#endif
#define _CUSTOM_UI_INC_

#if !defined PAWNRAKNET_INC_
    #error "Please include <Pawn.RakNet> BEFORE <custom_ui>!"
#endif

#define CUSTOM_UI_PACKET_ID          (251)
#define CUSTOM_UI_RPC_OPEN           (0x80)
#define CUSTOM_UI_RPC_CLOSE          (0x81)
#define CUSTOM_UI_RPC_EVENT          (0x82)
#define CUSTOM_UI_RPC_EXEC           (0x83)
#define CUSTOM_UI_RPC_RESPONSE       (0x84)
#define CUSTOM_UI_RPC_HELLO          (0x85)

#define CUSTOM_UI_MAX_EVENT_LEN      (128)
#define CUSTOM_UI_MAX_PAYLOAD_LEN    (2048)

static bool:g_CustomUISupported[MAX_PLAYERS];
static g_CustomUIProtocol[MAX_PLAYERS];

forward OnPlayerCustomUIReady(playerid, protocolVersion);
forward OnPlayerCustomUIEvent(playerid, const event[], const payload[]);

// Helpers to write uint16-prefixed raw UTF-8 strings (matches C++ ReadCustomUiString)
static stock UI_WriteStr(BitStream:bs, const str[])
{
    new len = strlen(str);
    BS_WriteValue(bs, PR_UINT16, len);
    for (new i = 0; i < len; i++)
    {
        BS_WriteValue(bs, PR_UINT8, str[i] & 0xFF);
    }
}

static stock UI_ReadStr(BitStream:bs, dest[], maxLen)
{
    new len = 0;
    BS_ReadValue(bs, PR_UINT16, len);
    if (len < 0) len = 0;
    new copyLen = (len < maxLen - 1) ? len : (maxLen - 1);
    new byteVal;
    for (new i = 0; i < len; i++)
    {
        BS_ReadValue(bs, PR_UINT8, byteVal);
        if (i < copyLen)
        {
            dest[i] = byteVal;
        }
    }
    dest[copyLen] = EOS;
    return copyLen;
}

static stock UI_EscapeJson(const src[], dest[], maxLen)
{
    new j = 0;
    for (new i = 0; src[i] != EOS && j < maxLen - 2; i++)
    {
        new c = src[i];
        if (c == '"' || c == '\\')
        {
            if (j + 2 >= maxLen) break;
            dest[j++] = '\\';
            dest[j++] = c;
        }
        else if (c == '\n')
        {
            if (j + 2 >= maxLen) break;
            dest[j++] = '\\';
            dest[j++] = 'n';
        }
        else if (c == '\r')
        {
            continue;
        }
        else
        {
            dest[j++] = c;
        }
    }
    dest[j] = EOS;
}

// ============================================================================
// Public API for your gamemode (.pwn)
// ============================================================================

stock bool:UI_IsPlayerSupported(playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return false;
    return g_CustomUISupported[playerid];
}

stock UI_GetProtocolVersion(playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    return g_CustomUIProtocol[playerid];
}

stock UI_Open(playerid, const url[] = "local://index.html", bool:interactive = true)
{
    if (!IsPlayerConnected(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs, PR_UINT8, CUSTOM_UI_PACKET_ID, PR_UINT16, CUSTOM_UI_RPC_OPEN);
    UI_WriteStr(bs, url);
    BS_WriteValue(bs, PR_UINT8, interactive ? 1 : 0);

    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock UI_Close(playerid)
{
    if (!IsPlayerConnected(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs, PR_UINT8, CUSTOM_UI_PACKET_ID, PR_UINT16, CUSTOM_UI_RPC_CLOSE);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock UI_Emit(playerid, const event[], const jsonPayload[] = "{}")
{
    if (!IsPlayerConnected(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs, PR_UINT8, CUSTOM_UI_PACKET_ID, PR_UINT16, CUSTOM_UI_RPC_EVENT);
    UI_WriteStr(bs, event);
    UI_WriteStr(bs, jsonPayload);

    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock UI_Exec(playerid, const jsCode[])
{
    if (!IsPlayerConnected(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs, PR_UINT8, CUSTOM_UI_PACKET_ID, PR_UINT16, CUSTOM_UI_RPC_EXEC);
    UI_WriteStr(bs, jsCode);

    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock UI_Notify(playerid, const message[], const type[] = "info", durationMs = 3500)
{
    if (!IsPlayerConnected(playerid)) return 0;

    new escaped[512];
    new json[640];
    UI_EscapeJson(message, escaped, sizeof(escaped));
    format(json, sizeof(json), "{\"message\":\"%s\",\"type\":\"%s\",\"duration\":%d}", escaped, type, durationMs);
    return UI_Emit(playerid, "notify", json);
}

// ============================================================================
// Incoming Packet Hook (Client -> Server)
// ============================================================================

IPacket:CUSTOM_UI_PACKET_ID(playerid, BitStream:bs)
{
    new packetId = 0, rpcId = 0;
    BS_ResetReadPointer(bs);
    BS_ReadValue(bs, PR_UINT8, packetId, PR_UINT16, rpcId);

    if (rpcId == CUSTOM_UI_RPC_HELLO)
    {
        new protoVer = 0;
        BS_ReadValue(bs, PR_UINT16, protoVer);
        g_CustomUISupported[playerid] = true;
        g_CustomUIProtocol[playerid] = protoVer;
        CallLocalFunction("OnPlayerCustomUIReady", "ii", playerid, protoVer);
        return 0; // consumed
    }
    else if (rpcId == CUSTOM_UI_RPC_RESPONSE)
    {
        new eventName[CUSTOM_UI_MAX_EVENT_LEN];
        new payload[CUSTOM_UI_MAX_PAYLOAD_LEN];
        UI_ReadStr(bs, eventName, sizeof(eventName));
        UI_ReadStr(bs, payload, sizeof(payload));
        CallLocalFunction("OnPlayerCustomUIEvent", "iss", playerid, eventName, payload);
        return 0; // consumed
    }

    // Leave other ID_CUSTOM_RPC sub-IDs untouched.
    BS_ResetReadPointer(bs);
    return 1;
}

// Reset state on disconnect (hook-safe)
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect CUI_OnPlayerDisconnect

#if defined CUI_OnPlayerDisconnect
    forward CUI_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    g_CustomUISupported[playerid] = false;
    g_CustomUIProtocol[playerid] = 0;
    #if defined CUI_OnPlayerDisconnect
        return CUI_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
