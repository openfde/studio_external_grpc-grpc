/*
 *
 * Copyright 2016 gRPC authors.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include <string>

#include <grpcpp/grpcpp.h>

namespace grpc {
<<<<<<< HEAD   (1adb46 Upgrade gRPC to version 1.50.2.)
std::string Version() { return "1.50.2"; }
=======
std::string Version() { return GRPC_CPP_VERSION_STRING; }
>>>>>>> BRANCH (0879d3 Bump from v1.51.2 to v1.51.3 (#32425))
}  // namespace grpc
