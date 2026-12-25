# Suo 0.1.0

Suo on 12-ääninen ambient-syntetisaattori (VST3 ja standalone). Jokainen soiva sävel tulee MIDI-koskettimelta. Kaikki kerrokset syntyvät reaaliajassa ilman sampleja. Kosketusvoimakkuus määrää äänen tason ja vaikuttaa vedenpaineeseen.

## Aloita tästä

Valitse **Halla** ja pidä sointua 15–30 sekuntia. Seuraa vedenpainetta. Avaa pintaa modulaatiopyörällä ja päästä koskettimet ylös eri aikoina. Vertaa samaa soittoa ensin **Mustavedellä** ja sitten **Lasisiivillä**. Sustain-pedaali toimii normaalisti, pitch bend liikkuu ±2 puolisävelaskelta. Presetin vaihto säilyttää lähtötason.

| Säädin | Vaikutus |
|---|---|
| Turve | Lisää painoa soitetulle perustaajuudelle. |
| Vedenpinta | Avaa ylempien osasävelten tasoa. |
| Hyttyset | Kaksi siipiääntä toisen osasävelen ympärillä. Hidas interferenssi leviää stereokuvassa. |
| Parvi | Surviaissääskistä inspiroituneet hitaat vaiheet vetävät toisiaan puoleensa. Niiden yhteinen liike kuuluu neljännessä ja kuudennessa osasävelessä. |
| Korento | Liike veden yli kirkastaa ja siirtää ääntä hetkeksi sivusuunnassa. |
| Kuplat | Kunkin äänen paine purkautuu pehmeänä korostuksena viidennellä osasävelellä. |
| Vire | Suuri arvo pitää hyttyset lähellä puhdasta oktaavia. Perustaajuus pysyy paikallaan. |
| Liike | Muuttaa tuulen, parven, korentojen ja kuplien nopeutta. |
| Muisti | Määrää yhteisen vedenpaineen reaktionopeuden ja kuplan vaimenemisen. |
| Nousu ja Häntä | Sekunteja lähes täyteen voimakkuuteen ja noin 60 dB:n vaimenemiseen. |
| Sumu | Neljän viiveen vaimeneva hajakaiku. |
| Taso | Lähtövoimakkuus ennen DC-estoa ja yhteistä stereolimitointia. |

**Kesäyön parvi** painottaa siipiä. **Korennon lento** liikkuu nopeasti. **Rahkasammal** vastaa lyhyeen kosketukseen, **Sudet sumussa** on epävakaa ja hidas. **Ojitus** vie liikkeen äärimmilleen. **Yötön yö** avautuu seitsemässä sekunnissa ja jää pitkäksi aikaa ilmaan.

## Miksi juuri nämä hyönteiset?

Hyttyset, surviaissääsket ja sudenkorennot antavat kolme eri aikamittakaavaa. Siivenisku on äänilähde, parvi muovaa yhteistä hengitystä ja yksittäisen korennon lento piirtää liikkeen tilaan. Malli on sävellys- ja soittokäyttöön tehty tulkinta. Taustaa tarjoavat [Oulun yliopiston hyönteisaineisto](https://www.oulu.fi/northnature/finnish/Suomi/elaimethy2.html), [sudenkorentojen elinympäristöt](https://www.sudenkorento.fi/kwiki/Sudenkorentojen_elinymp%C3%A4rist%C3%B6t) ja [hyttysten lentoääniä käsittelevä tutkimus](https://pmc.ncbi.nlm.nih.gov/articles/PMC8754303/).

## Kääntäminen

CMake 3.22 tai uudempi sekä C++17. JUCE haetaan automaattisesti. Windowsissa käytä Visual Studio 2022:n x64-työkaluja.

```sh
cmake -B build
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Pelkkä moottoritesti onnistuu myös ilman JUCEa lisäämällä ensimmäiseen komentoon -DSUO_ENGINE_ONLY=ON. GitHub Actions paketoi Suo.exe:n ja koko Suo.vst3-kansion. Käytä MIDI-koskettimistoa tai DAW:n MIDI-raitaa. Tila tallentaa säätimet ja presetin. Kaikuhäntä ja paine käynnistyvät puhtaalta pöydältä uutta instanssia avatessa.
