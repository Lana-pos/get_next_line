/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spostica <spostica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 19:22:52 by spostica          #+#    #+#             */
/*   Updated: 2025/11/15 16:31:25 by spostica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (s == NULL)
		return (0);
	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;
	size_t	length_s;
	char	temporary;

	if (s == NULL)
		return (NULL);
	i = 0;
	length_s = ft_strlen(s);
	temporary = (char)c;
	while (i <= length_s)
	{
		if (s[i] == temporary)
			return ((char *)(s + i));
		i++;
	}
	return (NULL);
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	size_t	length;
	char	*d;

	if (s == NULL)
	{
		d = (char *)malloc(1);
		if (d == NULL)
			return (NULL);
		d[0] = '\0';
		return (d);
	}
	i = 0;
	length = ft_strlen(s);
	d = (char *)malloc(sizeof(char) * (length + 1));
	if (!d)
		return (NULL);
	while (i < length)
	{
		d[i] = s[i];
		i++;
	}
	d[i] = '\0';
	return (d);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	char	*str;

	if (s == NULL)
		return (NULL);
	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	if (len > ft_strlen(s) - start)
		len = ft_strlen(s) - start;
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (str == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		str[i] = s[start + i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_strjoin(char *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	size_t	len1;
	size_t	len2;
	char	*res;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	res = (char *)malloc(len1 + len2 + 1);
	if (!res)
		return (free(s1), NULL);
	i = -1;
	while (++i < len1)
		res[i] = s1[i];
	j = -1;
	while (++j < len2)
		res[i + j] = s2[j];
	res[i + j] = '\0';
	return (free(s1), res);
}
