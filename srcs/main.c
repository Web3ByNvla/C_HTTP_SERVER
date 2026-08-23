#include "h_lybs.h"

int main(int argc, char **argv)
{
  int port; 
  int socket_descriptor;
  struct sockaddr_in sock;
  int is_bind;
  int is_listen;
  int new_socket_descriptor;
  socklen_t adress_len;
  char buffer[BUFFER_SIZE];
  ssize_t bytes_reads; 

  if (argc > 2)
  {
    error_handling("too few arguments");
    return (1); 
  }
  else if (argc == 1)
      port = 8080;
  else
  {
    if (!(ft_atoi(argv[1]) <= 65535 && ft_atoi(argv[1]) > 0))
    {
      error_handling("invlaid port, choose one between 1 & 65535");
      return (1);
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
  is_bind = bind(socket_descriptor, (struct sockaddr *)&sock, sizeof(sock));
if (is_bind == -1)
  {
    error_handling("Failed to bind struct");
    return (1);
  }
  is_listen = listen(socket_descriptor, 128);
  if (is_listen == -1)
  {
    error_handling("Failed to listen socket");
    return (1);
  }
  adress_len = sizeof(sock); 
  while (TRUE)
  {
    new_socket_descriptor = accept(socket_descriptor, (struct sockaddr*)&sock, &adress_len);
    if (new_socket_descriptor == -1)
    {
      error_handling("Error while creating new socket descriptor");
      return (1); 
    }
    bytes_reads = read(new_socket_descriptor, buffer, BUFFER_SIZE - 1);
    if (bytes_reads == -1)
    {
      error_handling("Error while reading the socket"); 
      return (1);
    }
    else if (bytes_reads == 0)
    {
      close(new_socket_descriptor); 
    }
    else 
    {
      buffer[bytes_reads] = '\0';
      int bytes_reads_sock = msg_socket(new_socket_descriptor, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
      if (bytes_reads_sock == -1)
      {
        error_handling("Error while writing the socket_msg");
        close(new_socket_descriptor);
        return(1); 
      }
      else if (bytes_reads_sock == 0)
        close(new_socket_descriptor);
        ft_putstr(buffer);
      close(new_socket_descriptor);
    }
  }
  return(0);
}
