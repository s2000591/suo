# Suo 0.5.0

Suo on 12-ääninen syntetisaattori rauhallisiin ambient-padeihin (VST3 ja standalone). Se on myös paikka, jota voi vain kuunnella: **Vapaus**-säädin antaa eläimille omat äänet, ja silloin suo soi ilman koskettimia. Kun Vapaus, Turvemuisti ja Taivaanvuohi ovat nollassa, jokainen sävel tulee MIDI-koskettimelta. Kaikki kerrokset syntyvät reaaliajassa ilman sampleja. Kosketusvoimakkuus määrää äänen tason ja vaikuttaa vedenpaineeseen.

[Kehityspäiväkirja – ratkaisujen perustelut, mittaukset ja jatkokokeet](docs/DEVLOG.md)

## Suo muistaa • 0.5.0

Aloita **Turpeen muistista**: pidä rauhallista sointua kymmenisen sekuntia, päästä irti ja odota. Valitse sitten **Yösuo** ja ole soittamatta mitään.

| Säädin | Vaikutus |
|---|---|
| Turvemuisti | Soitetut sävelet painuvat turpeeseen ja palaavat hitaina, tummina haamuina. Uusi sävel herättää sukulaisiaan (oktaavi, kvintti, kvartti, terssi). Hiljaisuudessa haamuja nousee itsestään, ja askeleet ja kurnutus lisäävät niitä. |
| Vapaus | Vasemmalla eläimet elävät soitetuissa sävelissä kuten ennen. Oikealla sammakot, hyttyset ja askeleet soivat omilla äänillään ja taustalla käy tuuli. Välissä eläinten sävelkorkeus vetää kohti soitettuja säveliä tai vahvinta muistoa. |
| Taivaanvuohi | Soidinlennon syöksyjen tiheys. Pyrstösulkien hurina laskeutuu korkealta, parhaiten Kuuloke-3D:llä. Jos Vapaus on nollassa, vuohi lentää vain soittaessa ja soitetussa harmoniassa. |

**Unohda** tyhjentää muistin. Muisti näkyy kartalla violetteina laikkuina (matalat sävelet alhaalla), ja soivan haamun ympärillä on rengas. Muisti karttuu, vaikka Turvemuisti olisi kiinni, ja se tallentuu projektiin. Puoliintumisaika on neljä minuuttia. Koska muisti jää talteen, sama kappale voi soida toisella kerralla eri tavalla. Paina Unohda ennen renderöintiä, jos haluat lähteä tyhjästä.

| Presetti | Kuunteluvinkki |
|---|---|
| Turpeen muisti | Soitin: hidas pad, jonka sävelet palaavat. Hiljenee kokonaan, jos mitään ei ole soitettu. |
| Aamu-usva | Hitain ja pehmein. Pitkä nousu, sammakoita ei ole. |
| Yösuo | Paikka: soi ilman koskettimia. Yksikin matala sointu jää kummittelemaan. |
| Viritetty yö | Sama yö, mutta eläimet hakeutuvat soittamaasi harmoniaan. |
| Soidin | Taivaanvuohi etualalla. |

Uudet lähdöt ovat vanhojen perässä: **Out 11** Sammakot, **Out 12** Taivaanvuohi ja **Out 13** Haamut. Sammakoiden oma lähtö saa ääntä vain, kun Vapaus on yli nollan. Vapaat hyttyset ja askeleet kulkevat vanhoissa lähdöissään, tuuli pääkanavassa.

Uudet säätimet ovat nollassa kaikissa 24 aiemmassa presetissä ja vanhoissa projekteissa. Aiemmat parametri-indeksit säilyvät. Isäntä, joka muistaa pluginin lähtöjen määrän, voi vaatia Suon lisäämistä uudelleen, jotta uudet lähdöt näkyvät.

## Marjasuo • 0.4.0

Aloita **Marjasuosta** ja pidä yhtä säveltä tai sointua pitkään. Seuraa kartan keltaisia ja punaisia marjoja sekä vihreitä renkaita. Kokeile nostaa **Ärhäkkyys** hitaasti nollasta täysille kesken pidon. **Rämeen raivo** aloittaa lähes täydellä ärhäkkyydellä. Molemmat näkymät näyttävät neljä uutta säädintä.

| Säädin | Vaikutus |
|---|---|
| Ärhäkkyys | Ääneen tarttuu ensin suodatettua kohinaa. Ylempänä perussävel säröytyy pehmeästi. Vedenpaine, eläinten liike, lähikäynnit ja soittamasi sävelet etenevät samoin koko säätöalueella. |
| Lakat | Mättäiden keltaiset marjat kasvattavat toista ja neljättä osasäveltä. Parhaissa oloissa kierros kestää noin 24 sekuntia ilman polkuja. |
| Karpalot | Kosteampien kohtien punaiset marjat vahvistavat viidettä ja yhdeksättä osasäveltä. Kypsyminen kestää samassa tilanteessa noin kaksi kertaa pidempään. |
| Sammakot | Kartan vihreä rengas näyttää kurnahduksen. Kostea painanne ja vilkas hyönteisliike lyhentävät odotusta. Sammakon liikahdus voi säikäyttää pieneliöitä. |

Kullakin kahdeksalla kaistalla on omat kasvupaikkansa ja lammikkonsa. Marjat ovat alussa eri kypsyysvaiheissa. Kosteus ja muurahaisten polut vaikuttavat kasvunopeuteen. Pudonneet marjat täydentävät paikallista ravintoa. Kurnahdukset sykkivät painetun tai hiipuvan sävelen perustaajuudella ja sen osasävelillä. Myös marjojen vaikutus kuuluu oman kaistan soivissa sävelissä. Marjat ja sammakot kuuluvat pääkanavan pohjaan, joten täysi **Lähikuva** häivyttää niiden suoran äänen. Niiden vaikutus pieneliöihin säilyy.

Ärhäkkyyden kohina seuraa jokaisen soivan äänen voimakkuutta ja kuplien purkauksia ennen 3D-käsittelyä ja lähtöihin jakoa. Kohinalla on oma satunnaislukujononsa. Pehmeä särö mallinnetaan perussävelen kolmannella ja viidennellä harmonisella, jotka vaimenevat erikseen näytteenottotaajuuden ylärajan lähestyessä. Tasoa kompensoidaan suuntaa antavasti. Nolla ohittaa käsittelyn.

Kaikissa 22 aiemmassa presetissä sekä vanhaa projektia ladattaessa uudet säätimet ovat nollassa. Aiemmat parametri-indeksit ja lähtöjärjestys säilyvät. Projektiin tallentuvat säädöt. Marjojen ja sammakoiden tilanne alustetaan uudelleen moottorin mukana.

## Lentoreitit • 0.3.0

Aloita **Lammen yllä** -presetistä ja pidä sointua pohjassa. Valitse **Tila ja lähdöt**. Kokeile ensin tavallista stereota ja kytke sitten **Kuuloke-3D** tavallisilla stereokuulokkeilla. Kytke kuunteluketjussa mahdollisesti oleva toinen tilaprosessori pois vertailun ajaksi. Kuuloketila, **Naamatusten**, reititykset ja lähdekohtainen miksaus säilyvät presettiä vaihtaessa ja tallentuvat projektin tilaan.

- **Naamatusten** säätää satunnaisten lähikäyntien tiheyttä. Nolla estää automaattiset vierailut. Yksi kuuluva eläin kerrallaan irtoaa, vaihtaa korkeutta ja etäisyyttä ja palaa takaisin. Lähellä siivistä erottuu lisää harmonisia ja pieneliöistä lyhyt rahahdus. Valinta painottuu aktiivisiin lähteisiin.
- **Kutsu** tuo kyseisen rivin lähteen lähelle heti soittaessasi. Myös kuplan voi kutsua. Pohjalla pitää olla soiva ääni ja kyseisen lähteen on oltava auki. Pintaeläimille tarvitaan myös Akustinen-säädintä. Käynnissä oleva vieras näkyy alapalkissa.
- **Erottelu** siirtää bassopohjaa keskelle ja antaa eri kerroksille omat liikeradat. **Kajo** lisää oktaavipainotteisia harmonisia sekä kevyen kaistan osasävelille 19–32. Kokeile ensin arvoja 0,10–0,30. Molemmat säätimet ovat presettikohtaisia ja aluksi nollassa 18 aiemmassa soinnissa.
- Säädä lähteiden tasoa kertoimella 0–2, käännä niiden liikerataa ±180° ja muuta etäisyyttä. Kauempana ääni vaimenee ja tummuu. Kaksoisnapsautus palauttaa oletuksen. Äänen tasoa voi säätää myös nollaan eläimen pysyessä mukana simulaatiossa.
- **Sääskiparvi** tuo siivet etualalle, **Kultasiipi** näyttää Kajon kirkkaamman puolen ja **Sammalhuone** painottaa lattian tasolla kulkevia ääniä.

### Lajikohtaiset VST3-lähdöt

Esimerkiksi hyppyhäntäiset granulaariseen suotimeen saat näin.

1. Valitse **Sammalhuone** ja avaa DAW:ssa Suon kuudes stereolähtö omalle mikseriraidalleen.
2. Napsauta Hyppyhäntäiset-rivin **Out 6** -painiketta. Tarkista, että myös oikean reunan reittisarakkeessa lukee **Out 6**.
3. Lisää granulaarisuodin sille raidalle. Voit ajaa useita stereopareja yhteiseen ryhmäkanavaan DAW:ssa.

| Stereopari | Kanavat | Sisältö |
|---|---|---|
| Main | 1–2 | Pohja, sävy, kosketus, yhteinen Sumu ja kaikki erottelemattomat lähteet |
| Out 2 | 3–4 | Hyttyset |
| Out 3 | 5–6 | Parvi |
| Out 4 | 7–8 | Korento |
| Out 5 | 9–10 | Kuplat |
| Out 6 | 11–12 | Hyppyhäntäiset |
| Out 7 | 13–14 | Kovakuoriaiset |
| Out 8 | 15–16 | Muurahaiset |
| Out 9 | 17–18 | Sammalpunkit |
| Out 10 | 19–20 | Hämähäkit |
| Out 11 | 21–22 | Sammakot (Vapaus) |
| Out 12 | 23–24 | Taivaanvuohi |
| Out 13 | 25–26 | Haamut |

Numerot kuvaavat järjestystä kaikkien lähtöjen ollessa auki. DAW voi näyttää aukollisen kokoonpanon tiiviimmin. **Main \*** tarkoittaa, että valittu lähtö on isännässä kiinni. Ääni palaa silloin pääkanavaan. Myös standalone toimii stereona. Tasonäytöt ovat käytössä kerroksia eroteltaessa.

Avoin ja valittu erillislähtö siirtää äänen pois Mainista ennen yhteistä kaikua. Mukana ovat lähteen oma stereokuva tai kuulokekäsittely, tasonsäätö, lähtötaso, DC-esto ja erillinen stereorajoitin. Reititys vaihtuu pehmeästi. Mahdollinen aiempi kaikuhäntä vaimenee loppuun. Eläimen vaikutukset muihin kerroksiin jäävät voimaan. Esimerkiksi kovakuoriaisen säikäyttämä hyppyhäntäinen kuuluu omassa lähdössään.

### Kuulokemallin alkuperä

Kuuloketila käyttää Bill Gardnerin ja Keith Martinin [MIT KEMAR -mittauksia](https://sound.media.mit.edu/resources/KEMAR.html) (© 1994 MIT Media Laboratory). Lähdeaineistona on libmysofa-paketin MIT_KEMAR_normal_pinna.sofa. Työkalu tools/kemar.py tuottaa mukaan käännetyt, yhteiseltä taajuusväritteeltään tasatut minimivaihesuodattimet ja korvien aikaerot. Erillistä tietokantaa tai verkkoyhteyttä ei tarvita soitettaessa.

Suo interpoloi suuntaa ja korkeutta liikkuville lähteille. Kuuntelijan oma pään muoto ja kuulokkeet vaikuttavat etenkin korkeuden ja etu–takasuunnan aistimiseen. Malli on yhteinen kaikille, ja pää pysyy paikallaan. Yli 88 kHz:n taajuuksilla kuulokesuodatus toimii sisäisesti puolella tai neljänneksellä näytteenottotaajuudesta. Muu soitin toimii isännän taajuudella.

## Rahkasammal • 0.2.0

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
