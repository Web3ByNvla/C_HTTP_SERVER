#include "h_lybs.h"

void  error_handling(char *error_msg)
{
  int   i; 

  i = 0;
  while(error_msg[i])
  {
    write(2, &error_msg[i], 1);
    i++; 
  }
}

int   ft_atoi(char *str)
{
  int   i;
  int   result; 
  int   sign; 

  i = 0; 
  result = 0;
  sign = 1; 
  while(str[i] == ' ')
    i++; 
  while(str[i] == '-' || str[i] == '+')
  {
    if (str[i] == '-')
      sign = -sign; 
    i++; 
  }
  while(str[i] >= '0' && str[i] <= '9')
  {
    result = result * 10 + (str[i] - '0');  
    i++; 
  }
  return (result * sign); 
}

int   ft_strlen(char *str)
{
  int   i; 

  i = 0; 
  while (str[i])
    i++;
  return(i); 
}

int  msg_socket(int socket_descriptor, char *msg) 
{
  int   len;

  len = ft_strlen(msg);
  return(write(socket_descriptor, msg, len));
}

void  ft_putstr(char *str)
{
  int i; 

  i = 0; 
  while(str[i])
  {
    write(1, &str[i], 1);
    i++; 
  }
}
