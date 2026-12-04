# Kuzey 6

6 sesli, polifonik, analog tarzı bir VST3 synth. Mimarisi klasik Oberheim/OB-6 tarzı synth'lerden esinlenmiştir: her seste iki VCO, sürekli dönen LP → Notch → HP durum değişkenli filtre ve X-Mod.

> Bağımsız bir projedir. Sequential, Oberheim veya Dave Smith Instruments ile bir bağlantısı yoktur ve onlar tarafından onaylanmamıştır.

## Özellikler

- OSC 1: sürekli değişken dalga (üçgen → testere → pals), pals genişliği, oktav (±2)
- OSC 2: dalga, pals genişliği, oktav, yarım ton (±12), ince ayar, Sync, Düşük Frekans modu, Tuş Takibi
- Mikser: OSC 1, OSC 2, Sub osilatör, Gürültü
- X-Mod: Filtre Zarfı ve OSC 2 → OSC 1 frekansı, OSC 1 dalgası, Cutoff
- Filtre: SEM tarzı 12 dB durum değişkenli filtre; LP-N-HP geçişi, Band Pass, zarf miktarı, tuş takibi, velocity
- Filtre ve Amfi için ayrı ADSR
- LFO: Sinüs, Üçgen, Testere, Ters Testere, Kare, Rastgele → Frekans, Pals Gen., Cutoff, Ses (mod tekerleği miktarı artırır)
- Genel: Glide, Unison, Vintage, Pitch bend aralığı, Ana ses
- Efektler: Koro, ping-pong gecikme, yankı
- MIDI: nota, velocity, pitch bend, mod tekerleği, sustain pedalı
- Fabrika sesleri: Init, Bulut Pad, Pirinç, Unison Lead, Sync Lead, Notch Süpürme, Kalın Bas, X-Mod Çan, BP Vokal

## Windows'a kurulum

- Kolay yol: Bu depodaki Actions sekmesinde "Windows derlemesi" çalışır. Bitince Artifacts bölümünden Kuzey6-Windows dosyasını indirip içindeki Kuzey6-Setup-1.0.0.exe'yi çalıştırın.
- Kendi bilgisayarınızda: Visual Studio 2022 ("C++ ile masaüstü geliştirme"), CMake ve isteğe bağlı Inno Setup 6 kurun, build.bat'a çift tıklayın.
- Elle: Kuzey 6.vst3 klasörünü C:\Program Files\Common Files\VST3\ içine kopyalayın.

DAW'ınızda eklenti listesini yeniden tarayın; Kuzey 6, "Kuzey Audio" altında enstrüman olarak görünür. Kurulum ayrıca DAW'sız çalışan bağımsız uygulamayı da ekler.

## İpuçları

- Knoblar: sürükleyin, Shift ile ince ayar, çift tıklama varsayılana döndürür.
- Sync süpürmesi: Sync açık, X-Mod'da Filtre Zarfı yukarı ve Frek. 1 seçili.
- Notch tınısı: LP-N-HP knobu ortada, rezonans açık, LFO → Cutoff.

## Lisans notu

JUCE 8 ile derlenir (AGPLv3 veya ticari JUCE lisansı). Kişisel kullanım için sorun yoktur; kapalı kaynak dağıtım için JUCE lisans koşullarına bakın.
