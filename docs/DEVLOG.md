# Suo – kehityspäiväkirja

Uusin merkintä on ensin. [README](../README.md) kuvaa säätimet ja reitityksen. Päiväkirjassa ovat perustelut, kokeet ja avoimet kysymykset.

## 25.12.2026 · 0.5.0 – suo muistaa ja soi itsekseen

[Muisti](../Source/Peat.h) · [Vapaat äänet](../Source/Wild.h) · [Testit](../tests/Test.cpp)

**Omistajan tavoite.** Ehkä ennemmin paikka, jota kuunnellaan, mutta soittimenakin käytettävä. Erityisesti rauhallisia ambient-padeja, ei Mehiläispesän tapaista trancesyntikkaa.

### Mitä tehtiin ja miksi

- **Turvemuisti.** Aiemmin simulaatio oli syvempi kuin se, mitä siitä kuului, ja kaikki loppui häntään. Nyt jokaisella koskettimella on kaksi kerrosta: tuore täyttyy soittaessa (6 s) ja valuu syvään (9 s), joka haalistuu (puoliintumisaika 240 s). Haamu on neljä kapeaa kohinaresonanssia osasävelillä 1, 2, 3 ja 5, joten se huojuu eikä kuulosta toistetulta nuotilta. Vanha muisto on tummempi ja enintään 17 senttiä alavireinen.
- **Takaisinkytkentä.** Herännyt haamu jättää turpeeseen 12 % syvyydestään. Muisto elää siis pidempään, jos se herää usein, mutta tunnin jatkuva herättely pysyi testissä rajoissa.
- **Vapaus** on yksi liuku viritetystä omaan ääneen. Eläimen sävelkorkeus haetaan lähimmästä soitetun sävelen harmonisesta ja vapautetaan logaritmisesti. Parillisilla kaistoilla on hyrisevä sammakko, parittomilla kupliva viitasammakko. Äänet ovat tulkintoja: niitä ei ole verrattu äänitteisiin.
- **Taivaanvuohi:** yhdestä kolmeen syöksyä sarjassa, hurina noin 385 Hz ja siiveniskut noin 10 kertaa sekunnissa.
- **Tuuli ja vapaat askeleet** lisättiin, koska ilman niitä eläinten välissä oli täysi hiljaisuus. Tämä oli Clauden oma lisäys.
- **Tasapaino.** Ensimmäisessä versiossa hyttynen oli Yösuossa 7 dB haamuja kovempi ja sammakko lähes kuulumaton. Lopullisessa eläinten 0,1 s:n huiput jäävät välille −27…−38 dB (askeleet hiljempaa), kun pad on noin −21 dB.

### Testit ja tulokset

- `remembering`: vajoaminen, puoliintuminen, sukulaissävelet, rajallisuus, paluu hiljaisuudesta, säilyminen (panic, prepare, tallennus) ja viallinen data. `freeVoices`: suo soi ilman nuotteja vain Vapauden ollessa auki, viritys toimii ja eläinten liikkeet pysyvät samoina Vapaudesta riippumatta. `mixer` tarkistaa myös uudet lähdöt.
- Aiemmat 24 presettiä renderöityvät bitilleen kuten 0.4.0 (9 s, stereo ja Kuuloke-3D, nuotit, kosketus ja kutsu; Linux, GCC 13, -O2).
- Moottoritestit läpi Releasena sekä ASanilla ja UBSanilla. Plugin ajettiin JUCE-testi-isännässä Linuxissa: tila tallentuu, muisti säilyy myös projektissa, joka tallennetaan ennen ensimmäistäkään äänilohkoa, ja 0.4.0:n tila avautuu hiljaisena.
- Kuorma kolmen äänen soinnulla uusissa preseteissä noin 4–7 % yhdestä ytimestä, Kuuloke-3D:llä Yösuossa noin 14 %.
- **Ei kuunneltu.** Tasot ja sävelkorkeudet on mitattu, sointia ei ole arvioitu korvin. DAW-testiä ei ole tehty.
- Ensimmäinen Windows-ajo kaatui testissä: moottori on 258 kt, ja useampi pinossa ylitti Windowsin 1 Mt:n pinon. Testit luovat moottorit nyt kekoon. Pluginin koodia vika ei koskenut.
- Korjattiin myös kaksi ohjetekstiä, joiden ä-kirjaimet näkyivät väärin.

### Avoinna

1. Kuuluvatko haamut muistona vai uutena nuottina? Ovatko ne sopivan harvassa?
2. Ovatko sammakko ja taivaanvuohi tunnistettavia vai pelkkiä efektejä? Oikeat äänitteet auttaisivat virittämään.
3. Satunnainen paluu ja tallentuva muisti tekevät renderöinnistä joka kerta vähän erilaisen. Tarvitaanko lukitus kappaleen kohtaan?

## 25.12.2026 · 0.4.0 – sama suo, erilainen sointi

[Muutos a3cbb09](https://github.com/s2000591/suo/commit/a3cbb09bbbb98885a7b67f0f835c5f32b3522f74) · [Rantamalli](../Source/Shore.h) · [Äänisynteesi](../Source/Bog.h) · [Testit](../tests/Test.cpp)

**Kehittäjän tavoite.** Pitkä ääni saa muuttua lähes sinimäisestä urkusoinnista kohinaiseksi ja lievästi säröiseksi. Säädintä käännettäessä saman hyönteisen pitää silti hypätä samassa paikassa samaan aikaan. Toisena tavoitteena oli antaa marjojen kypsymisen ja sammakoiden kurnutuksen vaikuttaa suohon eri aikamittakaavoissa.

### Mitä tehtiin ja miksi

- **Ärhäkkyys** lisää jokaisen soivan äänen amplitudiin suodatettua satunnaisvaihtelua. Kuplan purkaus korostaa sitä hetkeksi. Jokaisella äänellä on tätä varten oma satunnaislukujono, jolloin säädin ei siirrä simulaation tai lähikäyntien seuraavaa tapahtumaa. Särön sävy muodostuu vahvistamalla kolmatta ja viidettä harmonista. Ne voidaan vaimentaa erikseen ylärajalla. Voimakkuuskompensaatio on likimääräinen.
- **Lakat ja karpalot** kypsyvät kahdeksalla kaistalla. Lakka suosii mätästä ja korostaa toista ja neljättä osasäveltä. Karpalo suosii kosteampaa kohtaa ja nostaa viidettä ja yhdeksättä. Suotuisissa vakio-oloissa lakka kypsyy noin 24 sekunnissa, karpalo noin 48 sekunnissa. Eri aloitusvaiheet, kosteus ja muurahaisten polut hajauttavat tapahtumat. Pudonnut marja palauttaa ravintoa samaan ruutuun. Näin myös pieneliöiden käyttäytyminen voi muuttua.
- **Sammakoiden** odotus lyhenee, jos lammikossa on vettä ja kaistalla liikkuu pieneliöitä. Pulssit korostavat soivan äänen perustaajuutta sekä kolmatta ja seitsemättä osasäveltä. Liike nostaa säikähdystä lammikon kohdalla. Soittaja hallitsee sävelkorkeutta koko ajan.
- **Reititys ja tila.** Marjat ja kurnahdukset muuttavat pääkanavan pohjaa. Niille ei lisätty uusia väyliä. Täysi Lähikuva häivyttää niiden suoran osuuden. Aiemmat yhdeksän lisälähtöä sekä vanhat parametri-indeksit säilyvät. Uudet säätimet ovat nollassa kaikissa 22 aiemmassa presetissä. Projekti muistaa säädöt, mutta moottorin uudelleenalustus aloittaa simulaation alusta.

### Testit ja tulokset

- `seasons` tarkistaa kasvupaikat, kypsymisjärjestyksen, ravinnon palautumisen ja sammakoiden reaktion kuivuuteen ja vilkkaaseen pieneliötoimintaan.
- `interpretation` vertaa samoilla syötteillä toimivia moottoreita. Ärhäkkyyden automatisointi jätti näkyvän kartan, vedenpaineen, marjat, sammakoiden pulssit ja lähikäynnit samoiksi. Nopeiden äänimuutosten energia kasvoi neljässä portaassa. Tämä ei takaa koetun voimakkuuden pysymistä samana jokaisessa rekisterissä.
- `mixer` tarkistaa pääkanavan ja erillislähtöjen summan kaiuttimille ja kuulokkeille molemmilla Ärhäkkyyden ääriarvoilla. Kuiva, maltillisella tasolla ajettu vertailu ei takaa samaa summaa erillisten rajoittimien toimiessa.
- Linuxin G++-moottoritestit ja Windowsin Release-käännös sekä CTest läpäistiin. Paketin SHA-256 vastasi GitHubin ilmoittamaa arvoa. ZIP-tarkistus vahvisti, että mukana ovat Suo.exe ja Suo.vst3-kansio sisältöineen. [Windows-ajon tulos ja koontipaketti](https://github.com/s2000591/suo/actions/runs/51713246889) koskevat tämän version koodia. Erillistä DAW-kuuntelutestiä ei ole tehty tällä kierroksella.

### Kolme kuuntelukoetta

Yksi testiääni per tiedosto, voimakkuus 0,82. Tuore moottori, 48 kHz, lohko 240 näytettä, lähtökerroin 0,708. Jälkikäsittelynä kiinteä tasokorjaus arvoon −20 LUFS ja viimeisen puolen sekunnin häivytys. 24-bittinen stereo-WAV. Tiedostot jaettiin erikseen.

| Tiedosto | Pohja | MIDI | Pito / koko kesto | Kuuntelu |
|---|---|---:|---|---|
| Suo-Sammakot.wav | Marjasuo | 43 | 22 / 27 s | Stereo |
| Suo-Marjasuo.wav | Marjasuo | 48 | 53 / 60 s | Kuuloke-3D |
| Suo-Rameen-raivo.wav | Rämeen raivo | 41 | 20 / 25 s | Kuuloke-3D, Naamatusten 0,48 |

**Sammakot.** Lakat ja karpalot 0, sammakot 1. Turve 0,16, vedenpinta 0,42, hyttyset ja korento 0,035, parvi 0,05, kuplat 0,025, karheus 0,08, usva 0,06, nousu 0,38 s, häntä 4 s ja sumu 0,28. Kaistan kurnahdus ylitti arvon 0,02 kohdissa 1,76 s, 10,08 s ja 19,88 s. Lyhyessä monokuuntelussa ensimmäinen kurnahdus erottui pienenä sykkivänä sointivärin muutoksena.

**Marjasuo.** Molemmat marjat 1, sammakot 0, häntä 6 s. Soivan alueen lakka vaihteli välillä 0–0,89 ja karpalo välillä 0–0,83. Pitkä kesto valittiin hitaamman muutoksen vuoksi. Näyte ei eristä marjoja muusta pintatoiminnasta.

**Rämeen raivo.** Presetin Ärhäkkyys 0,87. Kohina erottui heti monokuuntelussa. Eri presetit, sävelkorkeudet ja erillinen tasokorjaus estävät päättelemästä pelkästään näistä tiedostoista, paljonko säädin yksin muuttaa voimakkuutta.

### Jatkokokeet, päätös auki

1. Mittaa samalla presetillä ja kosketuksella Ärhäkkyyden vaikutus hiljaiseen ja voimakkaaseen ääneen eri rekistereissä. Kuuntele myös erillislähtöjä ulkoisen efektin läpi.
2. Selvitä kuuntelulla, riittääkö säveleen sidottu kurnahdus vai tarvitaanko sammakolle erillinen, sijoitettava lähde. Säilytä vanhat väylänumerot.
3. Kokeile sokkona, erottuvatko lakka ja karpalo toisistaan ilman karttaa pitkän pidon aikana.

## Aiemmat vaiheet

- [0.3.0 · Lentoreitit](https://github.com/s2000591/suo/commit/3b1e78db0cbb8e1ea8847ec1d5b0e324947e0f0a) erotti lajit omiin stereolähtöihinsä ennen yhteistä kaikua. Tavoitteena oli viedä yksittäinen laji ulkoiseen käsittelyyn niin, että sen vaikutus suohon jatkuu. Kuulokemalli ja lähikäynnit muuttivat koettua paikkaa.
- [0.2.0 · Rahkasammal](https://github.com/s2000591/suo/commit/c002ce2a4044adc41f0f2924252de8816cf2f48e) lisäsi oman muistin pintaan. Polut, painaumat ja ravinto säilyttivät tapahtumien vaikutuksia yksittäistä askelta pidempään.
- [0.1.0 · Ensimmäinen moottori](https://github.com/s2000591/suo/commit/18eabc503dea87472ef6352b14b636a701f8d0d5) kytki 12 äänen liikkeen yhteiseen vedenpaineeseen. Soivat sävelet tulevat koskettimilta.
