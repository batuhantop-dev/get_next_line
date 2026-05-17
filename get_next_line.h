#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h> // read için

/* Eğer derleme sırasında -D BUFFER_SIZE verilmezse, varsayılan olarak 42 kullan */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

/* Ana Fonksiyon Prototipleri */
char	*get_next_line(int fd);

/* get_next_line.c içindeki yardımcı fonksiyonlar (İstersen .c içinde static de yapabilirsin) */
char	*read_to_stock(int fd, char *stock);
char	*extract_line(char *stock);
char	*clean_stock(char *stock);

/* get_next_line_utils.c içindeki araçlar */
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *s);
void	*ft_memcpy(void *dest, const void *src, size_t n);

#endif