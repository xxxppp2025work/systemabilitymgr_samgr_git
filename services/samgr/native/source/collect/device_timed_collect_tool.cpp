#include "device_timed_collect_tool.h"

#include <sys/stat.h>
#include <sys/types.h>

#include "preferences_errno.h"
#include "preferences_helper.h"
#include "preferences_value.h"
#include "sam_log.h"
#include "system_ability_manager.h"
using namespace std;
namespace OHOS {

shared_ptr<PreferencesUtil> PreferencesUtil::GetInstance()
{
    static std::shared_ptr<PreferencesUtil> instance = make_shared<PreferencesUtil>();
    return instance;
}

shared_ptr<NativePreferences::Preferences> PreferencesUtil::GetPreference()
{
    std::string path = GetPath();
    if (path.empty()) {
        return nullptr;
    }
    int errCode = ERR_INVALID_VALUE;
    std::shared_ptr<NativePreferences::Preferences> ptr =
        NativePreferences::PreferencesHelper::GetPreferences(path, errCode);
    if (ptr == nullptr) {
        HILOGE("GetPreference error code is %{public}d", errCode);
    }
    return ptr;
}

std::string PreferencesUtil::GetPath()
{
    return "/data/samgr/samgr.xml";
}

bool PreferencesUtil::SaveLong(const std::string &key, int64_t value)
{
    return Save(key, value);
}

bool PreferencesUtil::SaveFloat(const std::string &key, float value)
{
    return Save(key, value);
}

bool PreferencesUtil::SaveString(const std::string &key, std::string value)
{
    return Save(key, value);
}

template <typename T>
bool PreferencesUtil::Save(const std::string &key, const T &value)
{
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr == nullptr) {
        return false;
    }
    if (!SaveInner(ptr, key, value)) {
        HILOGE("SaveInner error");
        return false;
    }
    return RefreshSync();
}

bool PreferencesUtil::SaveInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const int64_t &value)
{
    return ptr->PutLong(key, value) == NativePreferences::E_OK;
}

bool PreferencesUtil::SaveInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const float &value)
{
    return ptr->PutFloat(key, value) == NativePreferences::E_OK;
}

bool PreferencesUtil::SaveInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const string &value)
{
    return ptr->PutString(key, value) == NativePreferences::E_OK;
}

std::map<std::string, NativePreferences::PreferencesValue> PreferencesUtil::ObtainAll()
{
    int errCode = ERR_INVALID_VALUE;
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr == nullptr) {
        HILOGI("GetPreferences error code is %{public}d", errCode);
        return {};
    }
    return ptr->GetAll();
}

int64_t PreferencesUtil::ObtainLong(const std::string &key, int64_t defValue)
{
    return Obtain(key, defValue);
}

float PreferencesUtil::ObtainFloat(const std::string &key, float defValue)
{
    return Obtain(key, defValue);
}

string PreferencesUtil::ObtainString(const std::string &key, std::string defValue)
{
    return Obtain(key, defValue);
}

template <typename T>
T PreferencesUtil::Obtain(const std::string &key, const T &defValue)
{
    int errCode = ERR_INVALID_VALUE;
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr == nullptr) {
        HILOGI("GetPreferences error code is %{public}d", errCode);
        return defValue;
    }
    return ObtainInner(ptr, key, defValue);
}

int64_t PreferencesUtil::ObtainInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const int64_t &defValue)
{
    return ptr->GetLong(key, defValue);
}

float PreferencesUtil::ObtainInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const float &defValue)
{
    return ptr->GetFloat(key, defValue);
}

std::string PreferencesUtil::ObtainInner(
    std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const std::string &defValue)
{
    return ptr->GetString(key, defValue);
}

bool PreferencesUtil::Remove(const std::string &key)
{
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr ==nullptr) {
        return false;
    }
    if (ptr->Delete(key) != NativePreferences::E_OK) {
        return false;
    }
    return RefreshSync();
}

bool PreferencesUtil::RemoveAll()
{
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr ==nullptr) {
        return false;
    }
    if (ptr->Clear() != NativePreferences::E_OK) {
        return false;
    }
    return RefreshSync();
}

bool PreferencesUtil::RefreshSync()
{
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr == nullptr) {
        HILOGE("RefreshSync error ptr is null");
        return false;
    }
    if (ptr->FlushSync() != NativePreferences::E_OK) {
        HILOGE("RefreshSync error");
        return false;
    }
    return true;
}

bool PreferencesUtil::IsExist(const std::string &key)
{
    std::shared_ptr<NativePreferences::Preferences> ptr = GetPreference();
    if (ptr == nullptr) {
        return false;
    }
    return ptr->HasKey(key);
}
}