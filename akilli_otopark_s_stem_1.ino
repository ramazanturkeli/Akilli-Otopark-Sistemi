#include <Servo.h>

// --- PIN AYARLARI ---
// Giriş sensörü pinleri
const int g_Trig = 2; 
const int g_Echo = 3; 
// Çıkış sensörü pinleri
const int c_Trig = 4; 
const int c_Echo = 5; 
// Lamba pinleri
const int g_Yesil = 6; 
const int g_Kirmizi = 7; 

Servo girisBariyer;
Servo cikisBariyer;

// --- DEĞİŞKENLER ---
int iceridekiArac = 0; // İçeride kaç araba olduğunu tutan sayaç
const int toplamKontenjan = 20; // Otopark kapasitesi
const int mesafeLimit = 15; // Sensörün görme mesafesi (15cm)

// Sensörden mesafe ölçmek için kullandığımız fonksiyon
long mesafeOku(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  
  long sure = pulseIn(echo, HIGH, 20000); 
  if (sure <= 0) return 999; // Hatalı ölçüm gelirse sistemi bozmasın diye yüksek değer veriyoruz
  return sure * 0.034 / 2;
}

void setup() {
  Serial.begin(9600); // Bilgisayara veri göndermek için başlattık
  
  // Pinlerin giriş-çıkış ayarları
  pinMode(g_Trig, OUTPUT); pinMode(g_Echo, INPUT);
  pinMode(c_Trig, OUTPUT); pinMode(c_Echo, INPUT);
  pinMode(g_Yesil, OUTPUT); pinMode(g_Kirmizi, OUTPUT);
  
  // Servoların hangi pine takılı olduğu
  girisBariyer.attach(9);
  cikisBariyer.attach(10);
  
  // Başlangıçta bariyerler kapalı olsun (0 derece)
  girisBariyer.write(0);
  cikisBariyer.write(0);
  
  Serial.println("Otopark sistemi calismaya hazir.");
}

void loop() {
  // 1. GİRİŞ KISMI (Burada araba girmesini kontrol ediyoruz)
  if (mesafeOku(g_Trig, g_Echo) < mesafeLimit) {
    delay(250); // Sensör anlık sapıtmasın diye çeyrek saniye emin oluyoruz
    if (mesafeOku(g_Trig, g_Echo) < mesafeLimit) { 
      if (iceridekiArac < toplamKontenjan) { // Yer varsa alalım
        iceridekiArac++;
        Serial.print("Araba girdi. Guncel sayi: "); Serial.println(iceridekiArac);
        
        girisBariyer.write(90); // Kapıyı aç
        delay(2500); // Geçmesi için süre tanıyalım
        girisBariyer.write(0); // Kapıyı kapat
        
        // Araba hala sensörün önündeyse bekle (tekrar tekrar saymasın)
        while(mesafeOku(g_Trig, g_Echo) < mesafeLimit) { delay(100); }
      }
    }
  }

  // 2. ÇIKIŞ KONTROLÜ
  if (mesafeOku(c_Trig, c_Echo) < mesafeLimit) {
    delay(250); // Emin olma payı
    if (mesafeOku(c_Trig, c_Echo) < mesafeLimit) { 
      if (iceridekiArac > 0) { // İçeride araba varsa çıkabilsin
        iceridekiArac--;
        Serial.print("Araba cikti. Guncel sayi: "); Serial.println(iceridekiArac);
        
        cikisBariyer.write(90); // Çıkış kapısını aç
        delay(2500);
        cikisBariyer.write(0);
        
        // Araba gidene kadar döngüyü burada tutuyoruz
        while(mesafeOku(c_Trig, c_Echo) < mesafeLimit) { delay(100); }
      }
    }
  }

  // LAMBALARIN AYARLANMASI
  if (iceridekiArac >= toplamKontenjan) {
    // Kapasite dolunca kırmızı yansın
    digitalWrite(g_Kirmizi, HIGH); 
    digitalWrite(g_Yesil, LOW);
  } else {
    // Yer varsa yeşil yansın
    digitalWrite(g_Kirmizi, LOW); 
    digitalWrite(g_Yesil, HIGH);
  }
}