#include "h_lybs.h"

int main(int argc, char **argv)
{
  int port; 
  int socket_descriptor;
  struct sockaddr_in sock;
  int succes_bind; 
  if (argc > 2)
  {
    error_handling("too few arguments");
    return(1); 
  }
  else if (argc == 1)
      port = 8080;
  else
  {
    if (!(ft_atoi(argv[1]) <= 65535 && ft_atoi(argv[1]) > 0))
    {
      error_handling("invlaid port, choose one between 1 & 65535");
      return(1);
    }
    port = ft_atoi(argv[1]); 
  }
  socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_descriptor == -1)
  {
      error_handling("Failed to creat socket");
      return (1);
  }
  sock.sin_port = htons(port); 
  sock.sin_addr.s_addr = htonl(INADDR_ANY);
  sock.sin_family = AF_INET;
  succes_bind = bind(socket_descriptor, (struct sockaddr *)&sock, sizeof(sock));
  if (succes_bind == -1)
  {
    error_handling("Failed to bind struct");
    return(1);
  }
  listen(socket_descriptor, 128)
  return(0);
}
