#include "c_load_system_ability_internal.h"
#include "c_load_system_ability.h"
#include "safwk_log.h"
using namespace OHOS;
namespace {
const std::string TAG = "SAMGR";
}

CSystemAbilityLoadCallbackInner::CSystemAbilityLoadCallbackInner(const void *userData)
    : userData_(userData)
{
}

CSystemAbilityLoadCallbackInner::~CSystemAbilityLoadCallbackInner()
{
}

CSystemAbilityLoadCallback::CSystemAbilityLoadCallback(CLoadCallback *cLoadcallback, 
    OnLoadSystemAbilitySuccessCb onLoadSuccess, OnLoadSystemAbilityFailCb onLoadFail)
    : cLoadcallback_(cLoadcallback), onLoadsystemAbilitysuccessCb_(onLoadSuccess),
    onLoadsystemAbilityfailCb_(onLoadFail)
{
}

CSystemAbilityLoadCallback::~CSystemAbilityLoadCallback()
{
}

void CSystemAbilityLoadCallback::OnLoadSystemAbilitySuccess(int32_t systemAbilityId,
    const CRemoteObject &remoteObject)
{
    if (onLoadsystemAbilitysuccessCb_ == nullptr || cLoadcallback_ == nullptr) {
        HILOGE(TAG, "onLoadsystemAbilitysuccessCb_ or cLoadcallback_ is null");
        return;
    }
    onLoadsystemAbilitysuccessCb_(cLoadcallback_, systemAbilityId, remoteObject);
}

void CSystemAbilityLoadCallback::OnLoadSystemAbilityFail(int32_t systemAbilityId)
{
    if (onLoadsystemAbilityfailCb_ == nullptr || cLoadcallback_ == nullptr) {
        HILOGE(TAG, "onLoadsystemAbilitysuccessCb_ or cLoadcallback_ is null");
        return;
    }
    onLoadsystemAbilityfailCb_(cLoadcallback_, systemAbilityId, remoteObject);
}

CLoadCallback *CreateCLoadCallback(OnLoadSystemAbilitySuccessCb onLoadsystemAbilitysuccess,
    OnStOnLoadSystemAbilityFailCbopCb onLoadsystemAbilityfail, const void *userData)
{
    if (onLoadsystemAbilitysuccess == nullptr || onLoadsystemAbilityfail == nullptr) {
        HILOGE(TAG, "CreateCLoadCallback failed");
        return nullptr;
    }
    auto cLoadcallback = new (std::nothrow) CSystemAbilityLoadCallbackInner(userData);
    if (cLoadcallback == nullptr) {
        HILOGE(TAG, "new CSystemAbilityLoadCallbackInner failed");
        return nullptr;
    }
    cLoadcallback->CSystemAbilityLoadCallback_ =
        new (std::nothrow) CSystemAbilityLoadCallback(cLoadcallback, onStart, onStop);
    if (cLoadcallback->CSystemAbilityLoadCallback_ == nullptr) {
        HILOGE(TAG, "new CSystemAbilityLoadCallback failed");
        delete cLoadcallback;
        return nullptr;
    }
    return cLoadcallback;
}