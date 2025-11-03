/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 11:19:46 by jderachi          #+#    #+#             */
/*   Updated: 2025/06/19 09:38:13 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*extract_line(int fd, char *content)
{
	char	*buffer;
	char	*tmp;
	int		rd_return;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	if (!content)
		content = ft_strdup("");
	rd_return = 1;
	while (!ft_strchr(content, '\n') && rd_return != 0)
	{
		rd_return = read(fd, buffer, BUFFER_SIZE);
		if (rd_return == -1)
			return (free(buffer), free(content), NULL);
		buffer[rd_return] = '\0';
		tmp = content;
		content = ft_strjoin(content, buffer);
		if (!content)
			return (free(buffer), free(tmp), NULL);
		free(tmp);
	}
	free(buffer);
	return (content);
}

char	*put_line_before_n(char *str)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	if (!str || str[0] == '\0')
		return (NULL);
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = str[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

char	*save_content_after(char	*content)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	while (content[i] && content[i] != '\n')
		i++;
	if (!content[i])
	{
		free(content);
		return (NULL);
	}
	str = malloc(sizeof(char) * (ft_strlen(content) - i + 1));
	if (!str)
		return (NULL);
	i++;
	j = 0;
	while (content[i])
		str[j++] = content[i++];
	str[j] = '\0';
	free(content);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*content;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	content = extract_line(fd, content);
	if (!content)
		return (NULL);
	if (content[0] == '\0')
	{
		free(content);
		content = NULL;
		return (NULL);
	}
	line = put_line_before_n(content);
	if (!line)
	{
		free(content);
		content = NULL;
		return (NULL);
	}
	content = save_content_after(content);
	return (line);
}
