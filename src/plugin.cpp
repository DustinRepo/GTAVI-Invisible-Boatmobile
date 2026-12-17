#include "natives.h"

namespace {
    Entity tracked{};

    bool IsFeroci(Entity veh) {
        return veh != Entity{} && ENTITY::DOES_ENTITY_EXIST(veh) && static_cast<uint64_t>(ENTITY::GET_ENTITY_MODEL(veh)) == 0x222F408B;
    }

    void HideVehicle(Entity veh) {
        if (!ENTITY::IS_ENTITY_VISIBLE(veh)) {
            ENTITY::SET_ENTITY_VISIBLE(veh, TRUE);
        }
        ENTITY::SET_ENTITY_ALPHA(veh, 0, FALSE);
    }

    void ShowVehicle(Entity veh) {
        if (veh != Entity{} && ENTITY::DOES_ENTITY_EXIST(veh)) {
            ENTITY::SET_ENTITY_VISIBLE(veh, TRUE);
            ENTITY::RESET_ENTITY_ALPHA(veh);
        }
    }

	Entity GetPlayerFeroci(Entity ped) {
        Entity candidates[4] = {
            PED::GET_VEHICLE_PED_IS_USING(ped, FALSE),
            PED::GET_VEHICLE_PED_IS_ENTERING(ped, FALSE),
            PLAYER::GET_PLAYERS_LAST_VEHICLE(),
            PLAYER::VI_GET_PLAYERS_LAST_VEHICLE_B()
        };

        for (const Entity& veh : candidates) {
            if (IsFeroci(veh)) {
                return veh;
            }
        }
        return Entity{};
    }

}

void ScriptMain() {
    while (true) {
        Entity ped = PLAYER::PLAYER_PED_ID();
        if (ped != Entity{}) {
            Entity veh = GetPlayerFeroci(ped);
            if (veh != Entity{}) {
                if (tracked != Entity{} && tracked != veh) {
                    ShowVehicle(tracked);
                }
                tracked = veh;
                HideVehicle(veh);
            } else if (IsFeroci(tracked)) {
                HideVehicle(tracked);
            } else {
                tracked = Entity{};
            }
        }

        WAIT(500);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(module);
        scriptRegister(module, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        ShowVehicle(tracked);
        scriptUnregister(module);
        break;
    }
    return TRUE;
}
