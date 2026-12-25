#ifndef MINITALK_H
# define MINITALK_H

# ifndef _POSIX_C_SOURCE
#  define _POSIX_C_SOURCE 200809L
# endif

# include "libft/libft.h"
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <unistd.h>

typedef struct s_data
{
	int	character;
	int	bits;
}		t_data;

void	handler(int sig, siginfo_t *info, void *context);
void	ack_handler(int sig);
void	send_char(pid_t server_pid, unsigned char c);

#endif
