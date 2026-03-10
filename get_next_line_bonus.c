/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysaikhuj <ysaikhuj@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 12:42:41 by ysaikhuj          #+#    #+#             */
/*   Updated: 2026/03/09 12:42:44 by ysaikhuj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*reminder(char *line)
{
	size_t	i;
	size_t	j;
	char	*str;

	i = 0;
	while (line[i] != 10 && line[i])
		i++;
	if (!line[i])
	{
		free(line);
		return (NULL);
	}
	str = (char *)malloc(ft_strlen(line) - i + 1);
	if (!str)
		return (NULL);
	j = 0;
	i++;
	while (line[i] != 0)
		str[j++] = line[i++];
	str[j] = 0;
	free(line);
	return (str);
}

static char	*new_line(char *line)
{
	int		i;
	char	*str;

	i = 0;
	if (!line[i])
		return (NULL);
	while (line[i] != 10 && line[i])
		i++;
	str = (char *)malloc(i + 2);
	if (!str)
		return (NULL);
	i = 0;
	while (line[i] != 0 && line[i] != 10)
	{
		str[i] = line[i];
		i++;
	}
	if (line[i] == 10)
		str[i++] = 10;
	str[i] = 0;
	return (str);
}

static char	*read_and_store(char *line, int fd)
{
	int		r;
	char	*str;

	str = (char *)malloc(BUFFER_SIZE + 1);
	if (!str)
		return (NULL);
	r = 1;
	while (!ft_strchr(line, 10) && r != 0)
	{
		r = read(fd, str, BUFFER_SIZE);
		if (r == -1)
		{
			free(str);
			free(line);
			return (NULL);
		}
		str[r] = '\0';
		line = ft_strjoin(line, str);
	}
	free(str);
	return (line);
}

char	*get_next_line(int fd)
{
	char		*str;
	static char	*line[1024];

	if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	line[fd] = read_and_store(line[fd], fd);
	if (line[fd])
	{
		str = new_line(line[fd]);
		line[fd] = reminder(line[fd]);
		return (str);
	}
	return (NULL);
}
