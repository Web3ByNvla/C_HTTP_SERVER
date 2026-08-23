#ifndef H_LYBS_H
#define H_LYBS_H

#define FALSE 0
#define TRUE  1
#define MAX_QUEU 128
#include <unistd.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

void  error_handling(char *error_msg);
int   ft_atoi(char *str);
int   ft_strlen(char *str);

#endif 
