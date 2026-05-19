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


/*
buffer size ön işlemci dediğimiz meanizmasına ait makro tanımdır ,
normal c değişkenlerinden int vs çok farklı çalışır
ifndef daha önce tanımlanmadıysa define buffersize kelimesinin değerini 42 olarak belirle
endif eğer şartı bloğunu burda bitir

define ramde yer kaplayan değişkenler değildir
derleme çalışmadan saniyeler önce çalışan bul ve değiştir komutlarıdır
 derleme  cc tuşuna bastığında  şu olur ön işlemci devreye girer
 gidip .h dosyasının içindeki bu tanımı okur

 sonra senin .c dosyalarının içine girer ve kodunda gördüğü bütün
 buffersize ları kelimeleri silip yerine fiziksel 42 yazar

 molunette test sistemi terminale şunu yazdı cc -d BUFFER_SIZE=100 get_next_line.c
-D bayrağı ile değer terminalden 100 olarak tanımlandı kodun derlenirken ih dosyanda ifndef
satırını görür bakar ki terminalden zaten tanımlanmış o yüzden o yüzden
alt satıra hiç inmez #define BUFFER_SİZE 42 kısmını atlar kova boyutu 100 olarak kalır


*/
