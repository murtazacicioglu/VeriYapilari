# Veri Yapıları

Bağlı listeleri, yığınları, kuyrukları ve diğer veri yapılarını kod üzerinden incelemek için ders örnekleri. Dersteki eski bağlantıları korumak için dosya yolları değiştirilmemiştir.

## Buradan başlayın: çalışır C örnekleri

Bir C17 derleyicisi (ör. GCC) yeterlidir. Her kaynak dosyayı **ayrı** derleyin: her birinin kendi `main` fonksiyonu vardır.

| Konu | Dosya | Derleme (GCC) | Beklenen çıktı |
|---|---|---|---|
| Tek yönlü bağlı liste | [h3.c](h3.c) | `gcc -std=c17 -Wall -Wextra -Wpedantic h3.c -o liste` | `30 -> 20 -> 10 -> 40 -> NULL` |
| Dizide yığın (LIFO) | [h5.c](h5.c) | `gcc -std=c17 -Wall -Wextra -Wpedantic h5.c -o yigin` | Çıkan: 30; Üst: 20; Boyut: 2 |
| Bağlı kuyruk (FIFO) | [hafta6.c](hafta6.c) | `gcc -std=c17 -Wall -Wextra -Wpedantic hafta6.c -o kuyruk` | Sırayla çıkan: 10, 20, 30; kalan: 40 |

Linux/macOS terminalinde örneğin `./kuyruk`, Windows PowerShell’de GCC (MinGW) ile `./kuyruk.exe` çalıştırın. Üç örnek de `--test` ile kendi sınır durumlarını doğrular:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Werror hafta6.c -o kuyruk
./kuyruk --test
```

Aynı testi liste ve yığın için sırasıyla `./liste --test` ve `./yigin --test` komutlarıyla çalıştırın. Liste; boş/tek elemanlı liste, geçersiz indis ve kuyruk ucu güncellemesini sınar. Yığın; boş yığını, kapasite aşımını ve LIFO sırasını; kuyruk ise FIFO sırasını ve boşaldıktan sonra yeniden kullanımını sınar.

## Karmaşıklık ve sınıf tartışması

- **Bağlı liste:** Başa ve sona ekleme O(1); arama ve indise erişim O(n). Düğüm zaten biliniyorsa sonrasına ekleme O(1).
- **Yığın:** Ekleme, çıkarma ve en üstteki elemana bakma O(1). Doluyken ekleme ve boşken çıkarma başarısızlık bildirir.
- **Kuyruk:** Sona ekleme, baştan çıkarma, boşluk kontrolü ve boyut sorgusu O(1). Son düğüm çıkınca hem baş hem son işaretçisi temizlenir.

## Çalışır C# laboratuvarları

[.NET 10 SDK](https://dotnet.microsoft.com/download/dotnet/10.0) gerekir. Harici NuGet paketi yoktur. Her örneğin ayrı proje dosyası vardır.

| Konu | Kaynak | Çalıştırma ve beklenen çıktı |
|---|---|---|
| Postfix ifade hesaplama | [h5.cs](h5.cs), [postfixUyg.cs](postfixUyg.cs) | `dotnet run --project Postfix.csproj -- "8 4 -"` → `8 4 - = 4` |
| Max-heap ile öncelik kuyruğu | [h10.cs](h10.cs) | `dotnet run --project MaxHeap.csproj` → kimlik/öncelik: 202/90, 303/70, 101/10 |

```sh
dotnet run --project Postfix.csproj -- --test
dotnet run --project MaxHeap.csproj -- --test
```

Postfix girdi simgeleri boşlukla ayrılır; negatif ve çok basamaklı tamsayılar desteklenir. Bölme tamsayı bölmesidir (sıfıra doğru yuvarlanır). Çıkarma ve bölmede önce sağ, sonra sol işleneni yığından alın. Bozuk ifade, sıfıra bölme ve taşma hata olarak bildirilir.

Heap'te en büyük önceliği okuma O(1), çıkarma O(log n), ekleme amortize O(log n) (dizi kapasitesi büyürse tek bir ekleme O(n) olabilir). Bir düğüm yer değiştirirken kimlik ve öncelik birlikte taşınır. Eşit önceliklerde geliş sırası korunmaz.

## Diğer ders materyalleri

- [h1.c](h1.c): Bağlı listeye giriş.
- [h4.cs](h4.cs): Çift yönlü ve dairesel liste, polinom toplama.
- [22-23 Projeler](22-23%20Projeler): Önceki dönem proje arşivi.

Bu bölümdeki arşiv örnekleri, yukarıdaki doğrulanmış C ve C# laboratuvarlarından ayrıdır.
