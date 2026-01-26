/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmubina <mmubina@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:15:57 by mmubina           #+#    #+#             */
/*   Updated: 2026/01/26 17:21:06 by mmubina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	ack_handler(int sig)
{
	(void)sig;
}

void	send_char(pid_t server_pid, unsigned char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if ((c >> bit) & 1)
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		pause();
		bit--;
	}
}

int	validate_and_setup(pid_t *server_pid, int argc, char **argv,
		struct sigaction *sa)
{
	if (argc != 3)
	{
		ft_putstr_fd("Usage: ./client <server_pid> <message>\n", 2);
		return (1);
	}
	*server_pid = ft_atoi(argv[1]);
	if (*server_pid <= 0)
	{
		ft_putstr_fd("Error: Invalid PID\n", 2);
		return (1);
	}
	sa->sa_handler = ack_handler;
	sa->sa_flags = 0;
	sigemptyset(&sa->sa_mask);
	sigaction(SIGUSR1, sa, NULL);
	return (0);
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	pid_t				server_pid;
	int					i;

	if (validate_and_setup(&server_pid, argc, argv, &sa))
		return (1);
	i = 0;
	while (argv[2][i])
	{
		send_char(server_pid, argv[2][i]);
		i++;
	}
	send_char(server_pid, '\0');
	return (0);
}
