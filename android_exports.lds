{
    global:
        /* All public C symbols start with grpc_ or gpr_ */
        grpc_*;
        gpr_*;

        /* All public C++ symbols are in namespaces grpc and grpc_impl */
        /* Normal and const symbols and variables */
        _ZN4grpc*;
        _ZN9grpc_impl*;
        _ZNK4grpc*;
        _ZNK9grpc_impl*;
        /* Virtual tables and thunks */
        _ZTVN4grpc*;
        _ZTVN9grpc_impl*;
        _ZTh*4grpc*;
        _ZTh*9grpc_impl*;

        /* Private symbol used by hardware/interfaces/automotive/remoteaccess/bind_to_device_socket_mutator */
        _Z24grpc_socket_mutator_initP19grpc_socket_mutatorPK26grpc_socket_mutator_vtable;
    local: *;
};