/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef OHOS_SAMGR_POSIX_HANDLER_H
#define OHOS_SAMGR_POSIX_HANDLER_H

#include <map>
#include <thread>
#include <shared_mutex>
#include <string>
#include <functional>
#include <sys/epoll.h>
#include <signal.h>
#include <sys/timerfd.h>
#include <sys/time.h>
#include <errno.h>
#include <unistd.h>
#include <mutex>
namespace OHOS {
class SamgrTimeHandler {
public:
    typedef std::function<void()> Task_type; // 任务类型
    ~SamgrTimeHandler();
    static SamgrTimeHandler* getInstance();
    bool PostTask(Task_type func, uint64_t delayTime);

private:
    SamgrTimeHandler();
    int epollfd;
    const static uint32_t INIT_NUM = 4;
    const static uint32_t MAX_EVENT = 8;
    std::recursive_mutex mtx_task;
    std::map<uint32_t, Task_type> timeFunc;
    void onTime(SamgrTimeHandler &handle, int number, struct epoll_event events[]);
};
} // namespace OHOS
#endif // OHOS_SAMGR_POSIX_HANDLER_H