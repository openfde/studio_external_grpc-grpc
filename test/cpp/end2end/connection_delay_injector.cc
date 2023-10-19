// Copyright 2016 gRPC authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "test/cpp/end2end/connection_delay_injector.h"

#include <memory>

#include "absl/memory/memory.h"
#include "absl/utility/utility.h"

<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
=======
#include "src/core/lib/gprpp/sync.h"

>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()
// defined in tcp_client.cc
extern grpc_tcp_client_vtable* grpc_tcp_client_impl;

namespace grpc {
namespace testing {

//
// ConnectionAttemptInjector
//

namespace {

grpc_tcp_client_vtable* g_original_vtable = nullptr;
<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
std::atomic<ConnectionAttemptInjector*> g_injector{nullptr};
=======

grpc_core::Mutex* g_mu = nullptr;
ConnectionAttemptInjector* g_injector ABSL_GUARDED_BY(*g_mu) = nullptr;
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()

void TcpConnectWithDelay(grpc_closure* closure, grpc_endpoint** ep,
                         grpc_pollset_set* interested_parties,
                         const grpc_channel_args* channel_args,
                         const grpc_resolved_address* addr,
                         grpc_core::Timestamp deadline) {
<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
  ConnectionAttemptInjector* injector = g_injector.load();
  if (injector == nullptr) {
    g_original_vtable->connect(closure, ep, interested_parties, channel_args,
                               addr, deadline);
    return;
  }
  injector->HandleConnection(closure, ep, interested_parties, channel_args,
                             addr, deadline);
=======
  grpc_core::MutexLock lock(g_mu);
  if (g_injector == nullptr) {
    g_original_vtable->connect(closure, ep, interested_parties, channel_args,
                               addr, deadline);
    return;
  }
  g_injector->HandleConnection(closure, ep, interested_parties, channel_args,
                               addr, deadline);
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()
}

grpc_tcp_client_vtable kDelayedConnectVTable = {TcpConnectWithDelay};

}  // namespace

void ConnectionAttemptInjector::Init() {
<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
=======
  g_mu = new grpc_core::Mutex();
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()
  g_original_vtable = grpc_tcp_client_impl;
  grpc_tcp_client_impl = &kDelayedConnectVTable;
}

<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
ConnectionAttemptInjector::ConnectionAttemptInjector() {
  GPR_ASSERT(g_injector.exchange(this) == nullptr);
=======
ConnectionAttemptInjector::~ConnectionAttemptInjector() {
  grpc_core::MutexLock lock(g_mu);
  g_injector = nullptr;
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()
}

<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
ConnectionAttemptInjector::~ConnectionAttemptInjector() {
  g_injector.store(nullptr);
=======
void ConnectionAttemptInjector::Start() {
  // Fail if ConnectionAttemptInjector::Init() was not called after
  // grpc_init() to inject the vtable.
  GPR_ASSERT(grpc_tcp_client_impl == &kDelayedConnectVTable);
  grpc_core::MutexLock lock(g_mu);
  GPR_ASSERT(g_injector == nullptr);
  g_injector = this;
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()
}

void ConnectionAttemptInjector::AttemptConnection(
    grpc_closure* closure, grpc_endpoint** ep,
    grpc_pollset_set* interested_parties, const grpc_channel_args* channel_args,
    const grpc_resolved_address* addr, grpc_core::Timestamp deadline) {
  g_original_vtable->connect(closure, ep, interested_parties, channel_args,
                             addr, deadline);
}

//
<<<<<<< HEAD   (2b6b38 Upgrade gRPC to version 1.46.7.)
// ConnectionDelayInjector
//

class ConnectionDelayInjector::InjectedDelay {
 public:
  InjectedDelay(grpc_core::Duration duration, grpc_closure* closure,
                grpc_endpoint** ep, grpc_pollset_set* interested_parties,
                const grpc_channel_args* channel_args,
                const grpc_resolved_address* addr,
                grpc_core::Timestamp deadline)
      : attempt_(closure, ep, interested_parties, channel_args, addr,
                 deadline) {
    GRPC_CLOSURE_INIT(&timer_callback_, TimerCallback, this, nullptr);
    grpc_core::Timestamp now = grpc_core::ExecCtx::Get()->Now();
    duration = std::min(duration, deadline - now);
    grpc_timer_init(&timer_, now + duration, &timer_callback_);
  }

 private:
  static void TimerCallback(void* arg, grpc_error_handle /*error*/) {
    auto* self = static_cast<InjectedDelay*>(arg);
    self->attempt_.Resume();
    delete self;
  }

  QueuedAttempt attempt_;
  grpc_timer timer_;
  grpc_closure timer_callback_;
};
=======
// ConnectionAttemptInjector::InjectedDelay
//

ConnectionAttemptInjector::InjectedDelay::InjectedDelay(
    grpc_core::Duration duration, grpc_closure* closure, grpc_endpoint** ep,
    grpc_pollset_set* interested_parties, const grpc_channel_args* channel_args,
    const grpc_resolved_address* addr, grpc_core::Timestamp deadline)
    : attempt_(closure, ep, interested_parties, channel_args, addr, deadline) {
  GRPC_CLOSURE_INIT(&timer_callback_, TimerCallback, this, nullptr);
  grpc_core::Timestamp now = grpc_core::ExecCtx::Get()->Now();
  duration = std::min(duration, deadline - now);
  grpc_timer_init(&timer_, now + duration, &timer_callback_);
}

void ConnectionAttemptInjector::InjectedDelay::TimerCallback(
    void* arg, grpc_error_handle /*error*/) {
  auto* self = static_cast<InjectedDelay*>(arg);
  self->BeforeResumingAction();
  self->attempt_.Resume();
  delete self;
}

//
// ConnectionDelayInjector
//
>>>>>>> BRANCH (02a110 [Backport][1.47] Fix python tests on kokoro macos monterey ()

void ConnectionDelayInjector::HandleConnection(
    grpc_closure* closure, grpc_endpoint** ep,
    grpc_pollset_set* interested_parties, const grpc_channel_args* channel_args,
    const grpc_resolved_address* addr, grpc_core::Timestamp deadline) {
  new InjectedDelay(duration_, closure, ep, interested_parties, channel_args,
                    addr, deadline);
}

}  // namespace testing
}  // namespace grpc
