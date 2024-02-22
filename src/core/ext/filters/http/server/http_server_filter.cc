//
//
// Copyright 2015 gRPC authors.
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
//
//

#include <grpc/support/port_platform.h>

#include "src/core/ext/filters/http/server/http_server_filter.h"

#include <functional>
#include <memory>
#include <utility>

#include "absl/base/attributes.h"
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
#include "absl/meta/type_traits.h"
=======
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
#include "absl/strings/string_view.h"
#include "absl/types/optional.h"

#include <grpc/impl/channel_arg_names.h>
#include <grpc/status.h>
#include <grpc/support/log.h>

#include "src/core/lib/channel/channel_args.h"
#include "src/core/lib/channel/channel_stack.h"
#include "src/core/lib/debug/trace.h"
#include "src/core/lib/promise/activity.h"
#include "src/core/lib/promise/context.h"
#include "src/core/lib/promise/map.h"
#include "src/core/lib/promise/pipe.h"
#include "src/core/lib/promise/poll.h"
#include "src/core/lib/promise/promise.h"
#include "src/core/lib/resource_quota/arena.h"
#include "src/core/lib/slice/percent_encoding.h"
#include "src/core/lib/slice/slice.h"
#include "src/core/lib/surface/call_trace.h"
#include "src/core/lib/transport/metadata_batch.h"

namespace grpc_core {

const NoInterceptor HttpServerFilter::Call::OnClientToServerMessage;
const NoInterceptor HttpServerFilter::Call::OnServerToClientMessage;
const NoInterceptor HttpServerFilter::Call::OnFinalize;

const grpc_channel_filter HttpServerFilter::kFilter =
    MakePromiseBasedFilter<HttpServerFilter, FilterEndpoint::kServer,
                           kFilterExaminesServerInitialMetadata>("http-server");

namespace {
void FilterOutgoingMetadata(ServerMetadata* md) {
  if (Slice* grpc_message = md->get_pointer(GrpcMessageMetadata())) {
    *grpc_message = PercentEncodeSlice(std::move(*grpc_message),
                                       PercentEncodingType::Compatible);
  }
}

ServerMetadataHandle MalformedRequest(absl::string_view explanation) {
  auto* arena = GetContext<Arena>();
  auto hdl = arena->MakePooled<ServerMetadata>(arena);
  hdl->Set(GrpcStatusMetadata(), GRPC_STATUS_UNKNOWN);
  hdl->Set(GrpcMessageMetadata(), Slice::FromStaticString(explanation));
  hdl->Set(GrpcTarPit(), Empty());
  return hdl;
}
}  // namespace

ServerMetadataHandle HttpServerFilter::Call::OnClientInitialMetadata(
    ClientMetadata& md, HttpServerFilter* filter) {
  auto method = md.get(HttpMethodMetadata());
  if (method.has_value()) {
    switch (*method) {
      case HttpMethodMetadata::kPost:
        break;
      case HttpMethodMetadata::kPut:
        if (filter->allow_put_requests_) {
          break;
        }
        ABSL_FALLTHROUGH_INTENDED;
      case HttpMethodMetadata::kInvalid:
      case HttpMethodMetadata::kGet:
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
        return Immediate(MalformedRequest("Bad method header"));
=======
        return MalformedRequest("Bad method header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
    }
  } else {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
    return Immediate(MalformedRequest("Missing :method header"));
=======
    return MalformedRequest("Missing :method header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  }

  auto te = md.Take(TeMetadata());
  if (te == TeMetadata::kTrailers) {
    // Do nothing, ok.
  } else if (!te.has_value()) {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
    return Immediate(MalformedRequest("Missing :te header"));
=======
    return MalformedRequest("Missing :te header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  } else {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
    return Immediate(MalformedRequest("Bad :te header"));
=======
    return MalformedRequest("Bad :te header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  }

  auto scheme = md.Take(HttpSchemeMetadata());
  if (scheme.has_value()) {
    if (*scheme == HttpSchemeMetadata::kInvalid) {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
      return Immediate(MalformedRequest("Bad :scheme header"));
=======
      return MalformedRequest("Bad :scheme header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
    }
  } else {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
    return Immediate(MalformedRequest("Missing :scheme header"));
=======
    return MalformedRequest("Missing :scheme header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  }

  md.Remove(ContentTypeMetadata());

  Slice* path_slice = md.get_pointer(HttpPathMetadata());
  if (path_slice == nullptr) {
<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
    return Immediate(MalformedRequest("Missing :path header"));
=======
    return MalformedRequest("Missing :path header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  }

  if (md.get_pointer(HttpAuthorityMetadata()) == nullptr) {
    absl::optional<Slice> host = md.Take(HostMetadata());
    if (host.has_value()) {
      md.Set(HttpAuthorityMetadata(), std::move(*host));
    }
  }

<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
  if (md->get_pointer(HttpAuthorityMetadata()) == nullptr) {
    return Immediate(MalformedRequest("Missing :authority header"));
=======
  if (md.get_pointer(HttpAuthorityMetadata()) == nullptr) {
    return MalformedRequest("Missing :authority header");
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
  }

  if (!filter->surface_user_agent_) {
    md.Remove(UserAgentMetadata());
  }

  return nullptr;
}

void HttpServerFilter::Call::OnServerInitialMetadata(ServerMetadata& md) {
  if (grpc_call_trace.enabled()) {
    gpr_log(GPR_INFO, "%s[http-server] Write metadata",
            Activity::current()->DebugTag().c_str());
  }
  FilterOutgoingMetadata(&md);
  md.Set(HttpStatusMetadata(), 200);
  md.Set(ContentTypeMetadata(), ContentTypeMetadata::kApplicationGrpc);
}

void HttpServerFilter::Call::OnServerTrailingMetadata(ServerMetadata& md) {
  FilterOutgoingMetadata(&md);
}

absl::StatusOr<HttpServerFilter> HttpServerFilter::Create(
    const ChannelArgs& args, ChannelFilter::Args) {
  return HttpServerFilter(
      args.GetBool(GRPC_ARG_SURFACE_USER_AGENT).value_or(true),
      args.GetBool(
              GRPC_ARG_DO_NOT_USE_UNLESS_YOU_HAVE_PERMISSION_FROM_GRPC_TEAM_ALLOW_BROKEN_PUT_REQUESTS)
          .value_or(false));
}

}  // namespace grpc_core
