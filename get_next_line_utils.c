/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btop <btop@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 20:08:04 by btop              #+#    #+#             */
/*   Updated: 2026/05/19 19:49:06 by btop             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}
//belirli bi karakterin ilk geçtiği yeri bulması
char	*ft_strchr(const char *s, int c)
{
	int	i;

	if (!s) // EKLENEN GÜVENLİK KONTROLÜ
		return (NULL);

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{//bellek alandaki veriyi başka bir alana bayt bayt kopyalaması
	size_t				i;
	unsigned char		*d;
	const unsigned char	*s;

	if (!dest && !src)
		return (0);
	i = 0;
	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dest);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new_str;
	size_t	len1;
	size_t	len2;

	if (!s2)
		return (NULL);

	len1 = 0;
	if (s1) // Eğer s1 NULL değilse uzunluğunu al (NULL ise len1 sıfır kalır)
		len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);

	new_str = (char *)malloc(sizeof(char) * (len1 + len2 + 1));
	if (!new_str)
		return (NULL);

	if (s1) // Eğer s1 varsa yeni yere kopyala
		ft_memcpy(new_str, s1, len1);

	ft_memcpy(new_str + len1, s2, len2); // s2'yi peşine ekle
	new_str[len1 + len2] = '\0';

	free((char *)s1); // s1 NULL olsa bile bu satır çökmez, güvenle çalışır

	return (new_str);
}


/*/ iki stringi birleştirip yeni bir string döndürür
char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new_str;
	size_t	len1;
	size_t	len2;

	if (!s1)
	{
		s1 = (char *)malloc(1 * sizeof(char));
		s1[0] = '\0';
	}
	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	new_str = (char *)malloc(sizeof(char) * (len1 + len2 + 1));
	if (!new_str)
		return (NULL);
	ft_memcpy(new_str, s1, len1);
	ft_memcpy(new_str + len1, s2, len2);
	new_str[len1 + len2] = '\0';
	free((char *)s1); //s1'in bellekteki yerini boşaltarak sızıntıyı önler
	return (new_str);
}*/

/*fd = 0 (Standard Input - stdin): Klavyedir. Klavyeden veri okumak için kullanılır (Az önce canlı testte yaptığımız şey).

    fd = 1 (Standard Output - stdout): Terminal ekranındır. printf veya write(1, ...) yaptığında yazılar buraya gider.

    fd = 2 (Standard Error - stderr): Hata ekranındır. Hata mesajları buraya basılır.
	*/
