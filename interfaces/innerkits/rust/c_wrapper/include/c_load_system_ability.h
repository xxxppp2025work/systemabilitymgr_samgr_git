#ifndef SAMGR_C_LOAD_SYSTEM_ABILITY_H
#define SAMGR_C_LOAD_SYSTEM_ABILITY_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "c_remote_object.h"

struct CSystemAbilityLoadCallbackInner;
typedef struct CSystemAbilityLoadCallbackInner CLoadCallback;
typedef void (*OnLoadSystemAbilitySuccessCb)(CLoadCallback *cLoadcallback, int32_t systemAbilityId,
    const CRemoteObject *Object);
typedef void (*OnLoadSystemAbilityFailCb)(CLoadCallback *cLoadcallback, int32_t systemAbilityId);

CLoadCallback *CreateCLoadCallback(OnLoadSystemAbilitySuccessCb onLoadsystemAbilitysuccess,
    OnLoadSystemAbilityFailCb onLoadsystemAbilityfail, const void *userData)
// const void *RemoteObjectGetUserData(CSystemAbility *systemability);
// bool MakeAndRegisterAbility(CSystemAbility* systemAbility, const void *userData);
// void DeleteNative(CSystemAbility *systemability);
#ifdef __cplusplus
}
#endif
#endif /* SAMGR_C_LOAD_SYSTEM_ABILITY_H */