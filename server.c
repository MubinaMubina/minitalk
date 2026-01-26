/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmubina <mmubina@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:15:29 by mmubina           #+#    #+#             */
/*   Updated: 2026/01/26 17:21:01 by mmubina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	handler(int sig, siginfo_t *info, void *context)
{
	static t_data	data = {0, 0};

	(void)context;
	if (sig == SIGUSR1)
		data.character = (data.character << 1) | 0;
	else if (sig == SIGUSR2)
		data.character = (data.character << 1) | 1;
	data.bits++;
	if (data.bits == 8)
	{
		write(1, &data.character, 1);
		if (data.character == '\0')
			write(1, "\n", 1);
		data.character = 0;
		data.bits = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_putnbr_fd(getpid(), 1);
	ft_putchar_fd('\n', 1);
	while (1)
		pause();
	return (0);
}
