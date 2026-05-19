#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int main(void)
{
	int fd;
	char *line;
	fd = open("test.txt" , O_RDONLY);

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
}


/*fd = 0 (Standard Input - stdin): Klavyedir. Klavyeden veri okumak için kullanılır (Az önce canlı testte yaptığımız şey).

    fd = 1 (Standard Output - stdout): Terminal ekranındır. printf veya write(1, ...) yaptığında yazılar buraya gider.

    fd = 2 (Standard Error - stderr): Hata ekranındır. Hata mesajları buraya basılır.

	Sen kendi kodunda open() fonksiyonu ile yeni bir dosya açtığında, sistem sana boştaki ilk sayıyı
	yani 3 numarasını verir. İkinci bir dosya açarsan o da 4 olur.

	eğer fd = open (test.txt) dersen fd nin içine test dosyasının açılma yolu eklenir

	close dersek eğer açtığımız dosyayı kapatıyoruz bilgisayarımız aynı anda fazla dosya açamaz
	veya bize leak gibi hataları almamak için yapıyoruz

	*/
