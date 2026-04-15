/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spostica <spostica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 19:23:10 by spostica          #+#    #+#             */
/*   Updated: 2025/11/18 16:03:46 by spostica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_fd_fill_buffer(int fd, char *str, char *buffer)
{
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(str);
			buffer[0] = '\0';
			return (NULL);
		}
		else if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		str = ft_strjoin(str, buffer);
		if (!str)
			return (NULL);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	if ((bytes_read == 0) && str && *str == '\0' && buffer[0] == '\0')
		return (free(str), NULL);
	return (str);
}

static char	*extract_line(char *str, char *buffer)
{
	char	*line;
	int		i;

	if (!str)
		return (NULL);
	if (str == NULL || str[0] == '\0')
		return (free(str), NULL);
	i = 0;
	while (str[i] != '\0' && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = ft_substr(str, 0, i);
	if (!line)
		return (free(str), NULL);
	ft_memmove(buffer, str + i, ft_strlen(str) - i + 1);
	free(str);
	return (line);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char	*t_d;
	unsigned char	*t_s;
	size_t			i;

	i = 0;
	t_d = (unsigned char *)dest;
	t_s = (unsigned char *)src;
	if (t_d == NULL && t_s == NULL)
		return (NULL);
	if (t_d > t_s)
	{
		while (n-- > 0)
		{
			t_d[n] = t_s[n];
		}
	}
	else
	{
		while (i < n)
		{
			t_d[i] = t_s[i];
			i++;
		}
	}
	return (dest);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup(buffer);
	line = read_fd_fill_buffer(fd, line, buffer);
	if (!line)
		return (NULL);
	line = extract_line(line, buffer);
	if (!line)
		return (NULL);
	return (line);
}
