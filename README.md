# Suo 0.2.0

Suo on 12-ääninen ambient-syntetisaattori (VST3 ja standalone). Jokainen soiva sävel tulee MIDI-koskettimelta. Kaikki kerrokset syntyvät reaaliajassa ilman sampleja. Kosketusvoimakkuus määrää äänen tason ja vaikuttaa vedenpaineeseen.

## Uutta versiossa 0.2.0

Aloita **Kasteesta**. Pidä matalaa sointua pitkään, vedä hiirellä sammaleella ja kuuntele, miten pinta vastaa. Nosta **Lähikuvaa** kuullaksesi askeleet läheltä. Presetti **Suurennuslasi** jättää kuuluviin pelkän akustisen pinnan. Myös siihen tarvitaan koskettimia. Pieneliöt muuttavat sointia ja tilaa, sävelet soitat itse.

Ensimmäiset yhdeksän presettiä säilyttävät aiemman sointinsa. Avaa niissä ensin Karheus tai Usva. Jos haluat kuulla sammalen, nosta vähintään yhtä kolmesta pintasäätimestä. Pelkkä kartan liike ei vielä kuulu.

| Säädin | Mitä kuulet |
|---|---|
| Karheus | Perussävel väistyy hieman. Liikkuva painotus tuo esiin jopa 18 osasäveltä. |
| Usva | Neljä kohinaresonanssia seuraa perussäveltä sekä kolmatta, kuudetta ja yhdettätoista osasäveltä. |
| Mureneminen | Ylä-äänet himmenevät eri tahdissa ja kohina voimistuu. Kokeile Karheuden kanssa. |
| Yhteisresonanssi | Korostaa painettujen ja hiipuvien äänten lähes yhteisiä osasäveliä. Kokeile oktaavia tai kvinttiä ja vapauta toinen ääni. |
| Vuorovaikutus | Vedenpaine, kuplat ja parven liike vaikuttavat toisiinsa. |
| Levottomuus | Muuttaa kävelyn, hyppyjen ja väijymisen aikamittakaavaa. |
| Akustinen | Askeleet ja hypyt herättävät pehmeästi syttyviä, soitettuun ääneen viritettyjä rapinoita. |
| Spektraalinen | Kosteus, painaumat, polut ja ravinto muuttavat osasävelten keskinäisiä voimakkuuksia. |
| Modulaatio | Ohjaa parvea, korennon liikettä ja kuplia ilman erillistä ääntä. |
| Lähikuva | Häivyttää muun soinnin ja nostaa Akustinen-reittiä. Täysillä vain se kuuluu. Jos Akustinen on nollassa, tuloksena on hiljaisuus. |

### Pieneliöt

32 × 32 ruudun sammal päivittyy 25 kertaa sekunnissa myös ikkunan ollessa kiinni. Reunat jatkuvat vastakkaiselle laidalle. Jokainen sävel vaikuttaa yhteen kahdeksasta kaistasta. Vedenpaine muuttaa paikallista kosteutta. Värähtely etenee naapuriruutuihin. Sinivihreä on märkää sammalta, oliivinvihreä kuivempaa ja kulta polkuja. Vaaleat välähdykset näyttävät tärinän. Kartan värit vastaavat kunkin lajin määräsäädintä.

- Hyppyhäntäiset hakeutuvat kosteaan. Voimakas värähdys voi käynnistää ketjureaktion.
- Kovakuoriaisen askel painaa sammalta kasaan. Painauma kerää kosteutta ja oikenee hitaasti.
- Muurahaiset etsivät ravintoa. Polut haihtuvat nopeasti vedessä.
- Sammalpunkit syövät hitaasti. Ravinnon uusiutuminen kestää minuutteja.
- Hämähäkit väijyvät vilkkailla reiteillä. Syöksy pysäyttää hetkeksi lähistön kulkijoita.

Pinta on soitinmalli. Enintään sata yksilöä toimii omassa tahdissaan. Tila tallentaa määrät ja säätimet. Yksilöiden sijainnit ja sammalen jäljet alkavat alusta kun moottori valmistellaan uudelleen. Myös vanhaan 0.1.0-tilaan palatessa uudet äänireitit sulkeutuvat. Tason automaatio säilyttää alkuperäisen tunnisteen ja indeksin.

### Uudet presetit

| Presetti | Kuunteluvinkki |
|---|---|
| Kaste | Kokeile ensin kaikkia kolmea pintareittiä yhdessä ja sulje ne sitten. |
| Kuiva mätäs | Kuuntele purevaa, kuivaa pintaa ja polkujen rapinaa. |
| Huurre | Kohinan sävelkorkeus seuraa sointua. |
| Hyppyhäntäiset | Kosketa karttaa hiirellä ja kuuntele ryöpsähdyksiä. |
| Maan alla | Tumma pohja, hitaat painaumat ja pitkä häntä. |
| Seitti | Vilkas pinta liikuttaa myös ilmassa olevaa parvea. |
| Saran terä | Avoin, nopea ja yläsävelrikas sointi. |
| Sammalyö | Anna pitkän soinnun elää vähintään puoli minuuttia. |
| Suurennuslasi | Pelkät askeleet. Laske Lähikuvaa tuodaksesi soinnun takaisin. |

## Alkuperäiset sointivärit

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
