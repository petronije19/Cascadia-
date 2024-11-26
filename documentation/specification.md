# **Specifikacija projekta "Cascadia"**

***Cascadia* je strateška društvena igra smeštena u predivni pejzaž pacifičkog severozapada, poznat po raznolikom ekosistemu i bogatoj fauni. Igrači preuzimaju ulogu kreatora prirodnog staništa, nastojeći da izgrade harmoničan ekosistem u kome se različite vrste divljih životinja mogu uspešno razvijati. Cilj igre je da igrači optimizuju raspored heksagonalnih pločica staništa i tokena životinja kako bi sakupili što više poena. Svaki potez podrazumeva biranje kombinacije pločice staništa i tokena životinje iz dostupne ponude, sa ciljem postizanja što bolje prostorne i strateške kombinacije. Pravila igre vode igrače ka stvaranju specifičnih obrazaca staništa i populacija životinja, a posebni zadaci za svaku vrstu životinja donose dodatne izazove i mogućnosti za osvajanje poena. Igra balansira jednostavna pravila i duboku stratešku dimenziju, omogućavajući igračima da uživaju u stvaranju prelepog pejzaža dok razvijaju svoje veštine donošenja odluka. Vizuelno upečatljiva i tematski bogata, Cascadia pruža iskustvo koje će podjednako oduševiti ljubitelje prirode, strateških igara i porodičnog druženja.**

**Digitalna verzija igre Cascadia osmišljena je tako da što vernije prenese čaroliju igre na ekrane. Glavni meni aplikacije pruža jednostavan pristup opcijama za početak igre, pregled pravila i uključivanje u igru sa više igrača. Aplikacija nudi intuitivan interfejs sa vizuelno vernim prikazom pločica i životinjskih tokena, uz interaktivne elemente za lako upravljanje tokom igre. Ugrađene su sve ključne mehanike originalne igre, sa dodatnim pogodnostima kao što su automatsko bodovanje i praćenje pravila, čime je omogućeno potpuno uživanje u igri bez brige o tehničkim detaljima.**

**Pružite svom ekosistemu život i takmičite se sa drugima dok otkrivate lepotu i ravnotežu Cascadia sveta!**

---

**U nastavku je dat opis aplikacije kroz dijagram klasa, dijagram slučajeva upotrebe i opis svakog slučaja upotrebe pojedinačno.**

<br>

## **Dijagram klasa**
---
![Class Diagram](./diagrams/ClassDiagram.png)

<br>

## **Dijagram slučajeva upotrebe**
---
![Use Case Diagram](./diagrams/UseCaseDiagram.png)

<br>

## **Slučaj upotrebe "Podešavanje okruženja"**

- **Kratak opis**: Aplikacija je pokrenuta, korisnik je u glavnom meniju kliknuo je na dugme podešavanja gde može da isključi, uključi ili promeni jačinu zvuka.

- **Akteri**: Igrač
	
- **Preduslovi**: Aplikacija je pokrenuta i otvoren je glavni meni.

- **Postuslovi**: Igrač je podesio okruženje.

- **Osnovni tok**:
	1. Igrač je kliknuo na dugme "Podešavanja okruženja"

	2. Aplikacija prikazuje prozor "Podešavanje okruženja"

		2.1. Ako Igrač klikne dugme "Muzika ON":

			2.1.1. Aplikacija pušta muziku

		2.2. Ako Igrač klikne dugme "Muzika OFF":

			2.2.1. Aplikacija gasi muziku

		2.3. Ako Igrač upotrebom dugmića (+ za pojačavanje i - za smanjenje) menja jačinu zvuka:

			2.3.1. Aplikacija registruje promene jačine zvuka

	3. Igrač je kliknuo na dugme "Nazad"

	4. Aplikacija prikazuje "Glavni meni"
			

- **Alternativni tokovi**: Neočekivani izlaz iz aplikacije -> Aplikacija se gasi. Ukoliko u nekom trenutku korisnik isključi aplikaciju, sve prethodne izmene se vraćaju na podrazumevane. Slučaj upotrebe se završava.

- **Podtokovi**: /

- **Specijalni zahtevi**: /

- **Dodatne informacije**: /

- **Dijagram sekvenci**:

![Sequence Diagram - Settings](./diagrams/SequenceSettings.png)

<br>

## **Slučaj upotrebe "Prikaži pravila igre"**

- **Kratak opis**: Aplikacija je pokrenuta, korisnik je u glavnom meniju kliknuo na dugme "Rules" koje otvara pdf pravila u pretraživaču. Situacija je identična kada korisnik u toku igranja igre klikne na dugme "Rules" u donjem levom uglu prozora igre.

- **Akteri**: Igrač
	
- **Preduslovi**: Aplikacija je pokrenuta i otvoren je glavni meni. Partija je uspesno inicijalizovana i započeto je igranje partije.

- **Postuslovi**: Igraču si prikazana pravila igre.

- **Osnovni tok**:
	
    1. Igrač je u glavnom meniju:

        1.1 Igrač je kliknuo na dugme "Rules"

        1.2 Aplikacija otvara rules.pdf u podrazumevanom pretraživaču

        1.3 Igraču su prikazana pravila
	
    2. Igrač igra partiju:

        2.1 Igrač je kliknuo na dugme "Rules"

        2.2 Aplikacija otvara rules.pdf u podrazumevanom pretraživaču

        2.3 Igraču su prikazana pravila
			

- **Alternativni tokovi**: Neočekivan izlaz iz aplikacije -> Aplikacija se gasi. PDF će ostati otvoren u pretraživaču dok ga korisnik ne zatvori.

- **Podtokovi**: /

- **Specijalni zahtevi**: /

- **Dodatne informacije**: Korisnik moze da nastavi korišćenje aplikacije dok su pravila otvorena u pretraživaču.

- **Dijagram sekvenci**:

![Sequence Diagram - Rules](./diagrams/SequenceDisplayRules.png)

<br>

## **Slučaj upotrebe "Kreiraj lobi"**

- **Kratak opis**: Igrač kreira lobi za igru, unosi svoje korisničko ime i čeka da se povežu ostali igrači

- **Akteri**: Igrač
          
- **Preduslovi**: Aplikacija je pokrenuta i prikazuje glavni meni.
          
- **Postuslovi**: Napravljen je lobi.
          
- **Osnovni tok**:

    1. Igrač je kliknuo dugme "Više igrača" iz glavnog menija.
    
    2. Iz otvorenog multiplejer menija igrač je kliknuo dugme "Kreiraj Lobi".
            
    3. Igrač šalje svoje korisničko ime.

        3.1. Server je prihvatio konekciju. Prelazi se na korak 4.
        
        3.2. Server nije prihvatio konekciju. Igraču se prikazuje opcija za ponovno slanje zahteva. Prelazi se na korak 3.
    
    4. Igrač čeka da se igri pridruže drugi igrači.
	     
    5. Igrač je kliknuo "Pokreni igru".
        
    6. Prelazi se na slučaj upotrebe "Inicijalizacija igre".
		
- **Alternativni tokovi**: Igrač izlazi iz aplikacije. Ukoliko je bilo povezanih korisnika, obaveštavaju se o tome.
          
- **Podtokovi**: /

- **Specijalni zahtevi**: Potrebno je da korisnik ima pristup internetu.
          
- **Dodatne informacije**: Igrač mora da obavesti druge igrače o kodu za ulazak u njegov lobi, kako bi oni mogli da se priključe istoj igri.

- **Dijagram sekvenci**:

![Sequence Diagram - Create Lobby](./diagrams/SequenceCreateLobby.png)

<br>

## **Slučaj upotrebe "Pridruži se lobiju"**

- **Kratak opis**: Igrač unosi svoje korisničko ime i kod za ulazak u lobi i konektuje se na server.

- **Akteri**: Igrač i Host.
          
- **Preduslovi**: Host je kreirao lobi.
          
- **Postuslovi**: Igrač se pridružio lobiju.
          
- **Osnovni tok**:

    1. Igrač je kliknuo dugme "Više igrača" iz glavnog menija.
    
    2. Iz otvorenog multiplejer menija igrač je kliknuo dugme "Pridruži se lobiju".
            
    3. Igrač šalje svoje korisničko ime i kod za ulazak u lobi.
    
    4. Proverava se da li je kod validan. Klijent pokušava da uspostavi vezu sa serverom.

        4.1. Kod nije ispravan, veza ne može da se uspostavi. Igrač se obaveštava i prelazi se na korak 3.
        
        4.2. Kod je ispravan, veza se uspostavlja. Igrač se obaveštava da je povezan sa hostom. Prelazi se na korak 5.
	     
    5. Igrač čeka da host pokrene igru.
        
    6. Prelazi se na slučaj upotrebe "Inicijalizacija igre".
		
- **Alternativni tokovi**:
    - Igrač izlazi iz aplikacije pre nego što je host pokrenuo igru. Njegovo ime se briše iz liste igrača na serveru.
    - Host izlazi iz aplikacije. Igrači se obaveštavaju i vraća se na glavni prozor.
          
- **Podtokovi**: /

- **Specijalni zahtevi**: Potrebno je da korisnici imaju pristup internetu.
          
- **Dodatne informacije**: Igrač mora da dobije od hosta kod za ulazak u lobi, kako bi mogao da se priključi njegovoj igri.

- **Dijagram sekvenci**:

![Sequence Diagram - Join Lobby](./diagrams/SequenceJoinLobby.png)

<br>

## **Slučaj upotrebe "Inicijalizacija igre"**

- **Kratak opis**: Ovaj slučaj upotrebe opisuje sve potrebne korake za pripremu igre Cascadia, uključujući raspodelu pločica, dodelu životinja, određivanje ciljeva za bodovanje i sve aktivnosti koje omogućavaju igračima da započnu partiju.Ovo je faza koja se dešava nakon što je lobi uspešno kreiran ili je pokrenuta igra za jednog igrača.

- **Akteri**: Igrači (1-4)
          
- **Preduslovi**: Lobi je uspešno kreiran (ako je online igra) i svi igrači su potvrdili da su spremni da započnu igru.
          
- **Postuslovi**: Igra je inicijalizovana, a svi potrebni resursi (pločice, životinje, ciljevi) su dodeljeni igračima i spremni su da započnu partiju.
          
- **Osnovni tok**:

    1. Aplikacija prihvata informacije o broju igrača iz slucaja upotrebe „Kreiraj lobi”.
    
    2. Aplikacija proverava da li je tu i dalje broj igrača koji je dobijen kao informacija:
    
        2.1. Ukoliko nije tu broj igrača koji je dostavljen prelazi se na korak 8
        
        2.2. Aplikacija svakom igraču dodeljuje po jedno od pet početnih staništa (tri spojena  šestougla)
        
        2.3. Aplikacija deli od ukupnog broja, 85 šestougaonih pločica svakom igraču po dvadeset:
        
            2.3.1. Ukoliko je dva igraca u igri bice 40 šestougaonih pločica
            
            2.3.2. Ukoliko je tri igraca u igri bice 60 šestougaonih pločica
            
            2.3.3. Ukoliko je cetiri igraca u igri bice 80 šestougaonih pločica
            
    3. Aplikacija dodeljuje jos 3 dodatne šestougaone pločice
    
    4. Nakon pripremljenih sredstava za igrače, aplikacija od ukupnog broja šestougaonih pločica bira 4, kreira „Game Window” i postavlja ih na „Game Window”
	     
    5. Aplikacija od 100 tokena sa zivotinajma bira 4 koja postavlja na „Game Window”:
    
        5.1. Ukoliko je izvučeno 4 iste životinje, aplikacija vraća tokene i ponavlja korak 5
        
        5.2. Ukoliko je sve proslo kako treba aplikacija prelazi na korak 6
        
    6. Aplikacija sa leve strane ekrana postavlja kartice na kojima se nalaze slike zivotinja I raspodela poena u zavisnosti od postignutih povezanih pravila susedstva(A)    
    
    7. Aplikacija priprema tokene prirode (šišarke) i prelazi se na korak 9
    
    8. Inicijalizacija igre se prekida i vraća se na slucaj upotrebe „Kreiraj lobi”
    
    9. Po zavrsetku ispravne inicijalizacije prelazi se na slucaj upotrbe „Igraj partiju” i prikazuje se  „Game Window”

		
- **Alternativni tokovi**:
    - A1: Neočekivani izlaz iz aplikacije. Ukoliko u bilo kojem koraku korisnik isključi aplikaciju, sve eventualno zapamćene informacije o trenutnoj partiji igre se poništavaju i aplikacija završava            rad. Slučaj upotrebe se završava.
          
- **Podtokovi**: /

- **Specijalni zahtevi**:
    - Ako se radi o "multiplayer" igri potrebno je da svi korisnici imaju pristup internetu.
    - Pločice moraju biti pravilno pomešane i raspoređene pre nego što igra počne.
    - Životinje i ciljevi moraju biti dodeljeni svakom igraču, a svaki igrač treba da bude obavešten o svojim ciljevima pre nego što igra počne da bi znao kako postavlja pločice tako da zadovolji            pravila o susedstvu.
          
- **Dodatne informacije**: Tokom inicijalizacije igre, aplikacija će zapamtiti u pozadini kako je podela izvršena I sta je dodeljeno kom igraču pre započinjanja igre.

- **Dijagram sekvenci**:

![Sequence Diagram - GameInitialization](./diagrams/SequenceInitializeGame.png)

<br>

## **Slučaj upotrebe "Igranje partije"**

- **Kratak opis**: Ovaj slučaj upotrebe opisuje glavni tok same igre Cascadia nakon inicijalizacije igre.

- **Akteri**: Igrači (1-4)

- **Preduslovi**: Partija je uspešno inicijalizovana.

- **Postuslovi**: Partija je završena i očekuje se prikaz rezultata.

- **Osnovni tok**:
    1. Aplikacija bira igrača koji će prvi započeti igru.
    2. Sve dok imamo slobodne pločice i tokene:

        2.1. Ako su sva četiri tokena ista:
		
            2.1.1. Aplikacija sklanja trenutne tokene sa table
            2.1.2. Aplikacija izvlači četiri nova tokena iz vrećice i stavlja ih na tablu
            2.1.3. Aplikacija vraća četiri stara tokena u vrećicu
            2.1.4. Prelazi se na korak 2.1.

        2.2. Ako je na trenutnom potezu "igrač koji nije stvaran igrač":

            2.2.1. Aplikacija bira nasumičnu kombinaciju pločice i tokena
            2.2.2. Aplikacija sklanja izabranu pločicu sa table
            2.2.3. Aplikacija sklanja izabrani token sa table
            2.2.4. Aplikacija bira nasumičnu pločicu i postavlja je na tablu
            2.2.5. Aplikacija bira nasumičan token i postavlja ga na tablu
            2.2.6. Prelazi se na korak 2.

        2.3. Ako su tri tokena ista:

            2.3.1. Aplikacija nudi trenutnom igraču da skloni tri ista tokena

            2.3.1. Ako igrač prihvati:

                2.3.1.1. Aplikacija sklanja tri ista tokena sa table
                2.3.1.2. Aplikacija izvlači tri nova tokena iz vrećice i stavlja ih na tablu
                2.3.1.3. Aplikacija vraća tri stara tokena u vrećicu
                2.3.1.4. Prelazi se na korak 2.4.

        2.4. Ako trenutni igrač odabere da iskoristi token prirode:

            2.4.1. Ako trenutni igrač izabere biranje bilo koje kombinacije pločica-token:

                2.4.1.1. Trenutni igrač bira bilo koju pločicu
                2.4.1.2. Trenutni igrač bira bilo koji token
                2.4.1.3. Prelazi se na korak 2.6.

            2.4.2. Ako trenutni igrač izabere promenu tokena:

                2.4.2.1. Trenutni igrač bira tokene koje želi da promeni
                2.4.2.2. Aplikacija sklanja izabrane tokene sa table
                2.4.2.3. Aplikacija bira nasumično isti broj tokena koji je sklonjen i postavlja ih na tablu
                2.4.2.4. Aplikacija vraća stare tokene u vrećicu
                2.4.2.5. Prelazi se na korak 2.5.

        2.5. Trenutni igrač bira kombinaciju pločica-token

        2.6. Trenutni igrač bira poziciju na svom staništu gde će postaviti pločicu

        2.7. Sve dok je pozicija nevalidna:

            2.7.1. Trenutni igrač bira poziciju na svom staništu gde će postaviti pločicu

        2.8. Aplikacija postavlja pločicu na izabranu poziciju

        2.9. Trenutni igrač bira pločicu na koju će postaviti token

        2.10. Sve dok je pozicija za token nevalidna:

            2.10.1. Trenutni igrač bira pločicu na koju će postaviti token

        2.11. Aplikacija postavlja token na izabranu pločicu

        2.12. Ako je token postavljen na pločicu sa tokenom prirode:

            2.12.1. Aplikacija dodeljuje igraču jedan token prirode
            2.12.2. Prelazi se na korak 2.13.

        2.13. Aplikacija izvlači pločicu i postavlja na mesto pločice koja je iskorišćena

        2.14. Aplikacija izvlači token iz vrećice i postavlja na mesto tokena koji je iskorišćen

        2.15. Aplikacija bira sledećeg igrača

        2.16. Prelazi se na korak 2.

    3. Prelazi se na slučaj upotrebe "Računanje i prikaz rezultata"

- **Alternativni tokovi**:
    - A1: Neočekivani izlaz iz aplikacije. Ako se radi o "singleplayer" igri ili "multiplayer" igri gde je iz aplikacije izašao korisnik koji hostuje igru, onda se sve eventualno zapamćene informacije o trenutnoj partiji igre poništavaju i aplikacija završava rad. Slučaj upotrebe se završava. Ako se radi o "multiplayer" igri gde je iz aplikacije izašao neki od igrača koji ne hostuje igru, njegova tabla se uklanja i igra se nastavlja tako što se ovaj igrač označava kao "igrač koji nije stvaran igrač".

- **Podtokovi**: /

- **Specijalni zahtevi**: Ako se radi o "multiplayer" igri potrebno je da svi korisnici imaju pristup internetu.

- **Dodatne informacije**:
    - Igrači se smenjuju pravilno nakon što aplikacija izabere prvog igrača u koraku 1.
    - "Igrač koji nije stvaran igrač" je naziv za igrača koji je bio u igri, ali je ugasio aplikaciju u multiplayer igri ili naziv za "protivnika" u singleplayer igri.

- **Dijagram sekvenci**:

![Sequence Diagram - Play Game](./diagrams/SequencePlayGame.png)

<br>

## **Slučaj upotrebe "Prikaži rezultate"**

- **Kratak opis**: Aplikacija izračunava konačan rezultat igre na osnovu pravila bodovanja i prikazuje ga igračima kroz interaktivni interfejs.

- **Akteri**: Igrači (1-4)

- **Preduslovi**: Partija je uspešno završena.

- **Postuslovi**: Rezultati su uspešno prikazani.

- **Osnovni tok**:

    1. Aplikacija izračunava bodove za sve igrače na osnovu pravila bodovanja

    2. Aplikacija otvara prozor u kome prikazuje tabelu sa rezultatima

        2.1. Ako igrač klikne dugme sa sličicom medveda:

            2.1.1 Aplikacija prikazuje pravila bodovanja sa tokenima medveda i broj osvojenih poena koristeći medveda

        2.2. Ako igrač klikne dugme sa sličicom orla:

            2.2.1. Aplikacija prikazuje pravila bodovanja sa tokenima orla i broj osvojenih poena koristeći orla

        2.3. Ako igrač klikne dugme sa sličicom ribe:

            2.3.1. Aplikacija prikazuje pravila bodovanja sa tokenima ribe i broj osvojenih poena koristeći ribu

        2.4. Ako igrač klikne dugme sa sličicom lisice:

            2.4.1. Aplikacija prikazuje pravila bodovanja sa tokenima lisice i broj odvojenih poena koristeći lisicu

        2.5. Ako igrač klikne dugme sa sličicom musa:

            2.5.1. Aplikacija prikazuje pravila za bodovanja sa tokenima musa i broj osvojenih poena koristeći musa

        2.6. Ako igrač klikne dugme sa sličicom tabele:

            2.6.1. Prelazi se na korak 2

        2.7. Ako igrač klikne dugme za vraćanje u glavni meni

            2.7.1. Aplikacija otvara prozor “Glavni meni”

- **Alternativni tokovi**: /

- **Podtokovi**: /

- **Specijalni zahtevi**: Ako se radi o “multiplayer” partiji, neophodno je da svi igrači imaju pristup internetu.

- **Dodatne informacije**: /

- **Dijagram sekvenci**:

![Sequence Diagram - Results](./diagrams/SequenceResultDisplay.png)
