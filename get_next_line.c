#include "get_next_line.h"

char *read_to_stock(int fd, char *stock)
//dosyayı buffer size parçaları halinde okuyup ilk \n karakterini görene kadar
// bu parçaları uç uca ekleyerek güvenli bir bütün oluşturuyor
{
	char	*buffer;
	int		read_bytes;

	// buffer için yer ayır (BUFFER_SIZE + '\0' için bir fazlası)
	buffer = malloc((BUFFER_SIZE +1) * sizeof(char));
	if (!buffer)
		return (NULL);
	read_bytes = 1; // İlk okuma için herhangi bir değere ihtiyacımız var
	// Depoda '\n' yoksa ve okuma bitmediyse döngüye devam et
	while (!ft_strchr(stock, '\n' ) && read_bytes != 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE); // BUFFER_SIZE kadar fd den oku buffer a yaz
		if (read_bytes == -1) // Okuma hatası varsa
		{
			free(buffer);
			free(stock);
			return (NULL);
		}
		buffer[read_bytes] = '\0'; // Okunan veriyi stringe çevir nasıl yapıyor
		// read byte byte okur ve string mtring anlamaz souna null koyarak onun string olduğunu anlarız
		stock = ft_strjoin(stock, buffer); // okunanı depoya ekle
		// depo boşsa str joine eklenen komut 1 satır ekle null satırı
	}
	free(buffer);
	return (stock);
}

// stocktan bir satır çıkarır ve döndürür satırın sonunda '\n' varsa onu da dahil eder
// örneğin stock "Hello\nWorld" ise döndürülecek satır "Hello\n" olur
char *etract_line(char *stock)
{
	int i ; // i, line için indeksler
	char *line; // line, döndürülecek satır için bellek alanı
	// güvenlik kontrolü: depo tamamen boşsa döndürülecek bir satır yoktu
	if (!stock[0])
		return (NULL);
	i = 0;
	// ilk olarak satırın uzunluğunu bul (\n görene veya metin bitenekadar say)
	while (stock[i] && stock[i] != '\n')
		i++;
	// sonras yeni satır için yer ayır
	// i uzunluk + olası '\n' null karakteri + \0 kapatıcı = i + 2
	line = malloc((i + 2) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	// en sonda harfleri yeni line değişkenine kopyala
	while (stock[i] != '\0' && stock[i] != '\n')
	{
		line[i] = stock[i];
		i++;
	}
	// eğer satırın sonunda '\n' varsa onu da ekle
	if (stock[i] == '\n')
	{
		line[i] = stock[i];
		i++;
	}
	// c string kuralı: kapanış işareti koyarak stringi sonlandır
	line[i] = '\0';
	return (line);
}

// stocktan bir satır çıkardıktan sonra kalan metni temizler ve yeni bir stock oluşturur
// örneğin stock "Hello\nWorld" ise extract_line ile "Hello\n" çıkarıldıktan sonra kalan "World" metni yeni stock olarak kalır
char	*clean_stock(char *stock)
{
	int		i;
	int		j;
	char 	*new_stock;

	i = 0;
	// ilk olarak satırın sonunu bul (\n görene veya metin bitenekadar say)
	while (stock[i] && stock[i] != '\n')
		i++;
	// eğer \n yoksa deponun sonuna gelmişiz (depo tamamen boşsa temizlenecek bir şey yoktu)
	if (!stock[i])
	{
		free(stock);
		return (NULL);
	}
	// sonraki aşama kalan veriler için yeni bir depo (bellek alanı) oluştur
	// i uzunluk + olası '\n' + \0 kapatıcı = i + 2
	new_stock = malloc((ft_strlen(stock) - i + 1) * sizeof(char));
	if (!new_stock)
	{
		free(stock);
		return (NULL);
	}
	i++; // \n den sonraki karakterden başlayarak kalan verileri yeni depoya kopyala
	j = 0;
	// en sonda da geriye kalan herşeyi yeni stock a kopyala
	while (stock[i] != '\0')
		new_stock[j++] = stock[i++];
	new_stock[j] = '\0'; // c string kuralı: kapanış işareti koyarak stringi sonlandır
	free(stock); // eski depoyu boşaltarak bellek sızıntısını önle
	return (new_stock);
}

// get_next_line fonksiyonu, verilen dosya tanıtıcısından bir satır okur ve döndürür
char *get_next_line(int fd)
{
	static char *stock; // stock, dosyadan okunan veriyi tutar ve bir sonraki çağrıda kullanılmak üzere saklar
	char *line; // line, get_next_line tarafından döndürülecek satır için bellek alanı

	if (fd < 0 || BUFFER_SIZE <= 0) // geçersiz dosya tanıtıcı veya geçersiz buffer boyutu kontrolü
		return (NULL);
	stock = read_to_stock(fd, stock); // dosyadan veriyi oku ve depoya ekle
	if (!stock) // okuma sırasında bir hata oluştuysa veya dosya sonuna gelindiyse
		return (NULL);
	line = etract_line(stock); // depodan bir satır çıkar
	stock = clean_stock(stock); // depoyu temizle ve kalan veriyi yeni bir stock olarak sakla
	return (line); // çıkarılan satırı döndür
}
