#ifndef _JSTD_INTERNAL_BSD_SOCKET_ERRORS_H_
#define _JSTD_INTERNAL_BSD_SOCKET_ERRORS_H_

namespace tc
{
namespace bsd_socket
{

    /**
    * Returns a string description of an error associated with a socket. 
    *
    * Linux:
    *   Uses 'strerror(errno)' to describe the most recent error. 
    *
    * Windows:
    *   Uses 'WSAGetLastError()' to describe the most recent error. 
    *
    * @internal
    *   The implementation is located in the file 'bsd_socket.cpp'.
    */
    const char* socket_error_string();

}
}
#endif//_JSTD_INTERNAL_BSD_SOCKET_ERRORS_H_