# FlowGraphSystem
FlowGraphSystem jest to system służący do analizy przepływu w sieci przepływowej. System składa się z trzech komponentów. Główny moduł napisany w Javie jest odpowiedzialny za interakcje z użytkownikiem oraz zarządzanie pozostałymi modułami. Następne dwa moduły odpowiadają za wyznaczanie przepływu oraz redukcje cykli. Moduł usuwający cykle został opisany tutaj:  https://github.com/ZaumNort/GraphCycleReducer . Drugi moduł wyznaczający przepływ implementuje algorytmy min-max, Dinitza oraz możliwego przepływu. Całość systemu opisano w pracy naukowej.

## Wymagania systemowe
System wymaga środowiska spełniającego następujące warunki:
- System operacyjny: Windows 64-bit,
- Zainstalowane środowisko Java (JDK) w wersji 21

## Kroki uruchomienia
Aby uruchomić system, należy wykonać poniższe kroki:
1. Pobrać projekt z niniejszego repozytorum oraz https://github.com/ZaumNort/GraphCycleReducer
2. Skompilować kody aplikacji C++, aby otrzymać pliki wykonywalne .exe.
3. Skompilować kody źródłowe aplikacji Java.
4. Otworzyć plik konfiguracyjny cppAppPaths.properties i wpisać pełne ścieżki do plików
   wykonywalnych aplikacji C++.
5. Uruchomić aplikację Java.

## Przetwarzane dane
System przetwarza sieci przepływowe z ograniczeniami pojemnościowymi (ang.
*capacited network*), którą definiujemy jako siódemkę:

$$
N_c = (V, E, l, c, s, t),
$$

gdzie:

- $V$ – zbiór wierzchołków,  
- $E$ – zbiór krawędzi,  
- $l(u, v)$ – dolne ograniczenie przepływu dla każdego łuku  $(u, v) \in E$,  
- $c(u, v)$ – górna pojemność przepływu dla łuku $(u, v) \in E$,  
- $s \in V$ – wyróżniony węzeł źródłowy,  
- $t \in V$ – wyróżniony węzeł ujściowy.

System jest wyposażony w fukcje do usuwania cykli, dzięki czemu jest zdolny przetwarzać zarówno cykliczne grafy skierowane (ang.*directed cyclic graphs,DCGs*), jak i acykliczne grafy skierowane (ang.*directed acyclic graphs,DAGs*).

### Sposoby wprowadzania danych
Do systemu graf można wprowadzić na dwa sposoby:
1. poprzez wczytanie pliku tekstowego z zmodyfikowaną listą sąsiedztwa,
2. poprzez wprowadzenie grafu za pomocą narzędzia do edycji.

W pierwszym przypadku w panelu menu należy nacisnąć przycisk "Load Graph" i następnie wybrać plik tekstowy z grafem. Jeśli struktura pliku oraz graf są poprawne to zostanie on wyświetlony w głównym panelu. W przeciwnym razie aplikacja wyświetli odpowiedni komunikat.
W przypadku ręcznego wprowadzenia grafu należy w panelu menu nacisnąć przycisk "Edit", a następnie wprowadzić źródło i ujście sieci oraz jej krawędzie. Po zakończeniu należy ponownie nacisnąc przycisk "Edit" w celu wyjścia z trybu edycji.
Jeśli utworzony graf jest poprawny, to zostanie wyświetlony w głownym panelu. W przeciwmnym razie pojawi się komunikat o błędzie i będzie wymagane poprawienie wprowadzanej struktury.

Wprowadzane dane są walidowane zarówno na etapie wprowadzania ich do systemu jak i w czasie jego działania, aby zapewnić jego poprawne funkcjonowanie. Poprawność sieci jest walidowana z wykorzystaniem klasy FlowGraphSystemGUI/src/main/java/graphapp/service/FlowNetworkModelValidator.java. 

Sprawdzane są następujące rzeczy:
1. czy sieć zawiera poprawne źródło i ujście,
2. czy na każdej krawędzi są prawidłowe ograniczenia,
3. czy wierzchołki nie posiadają pętli,
4. czy wszytkie wierzchołki są osiągalne z źródła,
5. czy każdy wierzchołek ma prawidłowy balans*.

Sieć spełniająca te warunki jest przez system interpretowana jako poprawna.

*Balans jest liczony zgodnie ze wzorem:

$b(v) = Σ_{e ∈ in(v)} l(e) − Σ_{e ∈ out(v)} l(e),$

gdzie: 
- $b(v)$ - balans wierzchołka $v$,
- $l(e)$ - dolne ograniczenie na krawędzi $l$,
- $e ∈ in(v)$ - krawędzie wchodzące do wierzchołka $v$,
- $e ∈ out(v)$ - krawędzie wychodzące z $v$.

### Struktura wprowadzanych danych
Zapisywane grafy są przechowywane w plikach tekstowych. Ich struktura, to lista sąsiedztwa rozszerzona o źródło, ujście oraz informacje o ograniczeniach i przepływie na każdej krawędzi.
  Ponizej przyklad poprawnie zapisanego grafu:
```bash
4 //liczba wierzchołków
s //źródło
t //ujście
s 1 1 2 3 //kolejne krawędzie w postaci from, to, lower_bound, current_flow, capacity
s 2 1 2 3
1 t 1 2 3
2 t 1 2 3
```

## Instrukcja użytkownika
### Przyciski w menu
Użytkownik ma możliwość sterowania aplikacją wykorzystująć do tego przyciski dostępne w panelu menu. Poniżej znajduje się opis każdego przycisku:
- Load Graph - Przycisk otwiera okienko w którym można wybrać plik tekstowy z grafem. Po wyborze poprawnego pliku rysowany jest graf.
- Save Graph - Przycisk otwiera okienko w którym można wybrać plik do którego zostanie zapisany graf.
- Refresh - Przycisk ponownie rysuje załadowany graf.
- Edit - Przycisk włącza/wyłącza tryb edycji.
- Min Flow - Przycisk uruchamia algorytmy wyznaczające minimalny przepływ. Po zakończeniu obliczeń sieć jest ponownie rysowana.
- Max Flow - Przycisk uruchamia algorytmy wyznaczające maksymalny przepływ. Przed wykonaniem faktycznego algorytmu wywoływany jest algorytm możliwego przepływu. Po zakończeniu obliczeń sieć jest ponownie rysowana.
- Feasible flow - Przycisk uruchamia algorytmy wyznaczające możliwy przepływ. Po zakończeniu obliczeń sieć jest ponownie rysowana.
- Delete Cycles - Przycisk uruchamia algorytmy przekształcające graf w jego acykliczny odpowiednik. Po zakończeniu obliczeń sieć jest ponownie rysowana.
  
### Oznaczenia na grafie 
Po poprawnym wprowadzeniu grafu do systemu jest on wyświetlany w głównym panelu aplikacji. Na grafie są stosowane następujące oznaczenia:
- Zielony wierzchołek - Źródło sieci.
- Czerwony wierzchołek - Ujście sieci.
- Niebieska krawędź - Na krawędzi występuje możliwy przepływ. 
- Żółta krawędź - Na krawędzi występuje minimalny przepływ.
- Zielona krawędź - Na krawędzi występuje maksymalny przepływ.
- Czerwona krawędź - Na krawędzi występuje niepoprawny przepływ.
- Etykieta na krawędzi - Wartości na etykiecie oznaczają od lewej odpowiednio dolne ograniczenie, obecny przepływ, pojemność.

### Edycja grafu
W celu uruchomienia trybu edycji należy wybrać w menu przycisk "Edit". Po naciśnięciu w formie tabeli zostaną przedstawione wszystkie krawędzie grafu. Dla każdej krawędzi można zmodyfikować wierzchołek z którego krawędź wychodzi, wierzchołek do którego krawędź wchodzi oraz wartości związane z przepływem, takie jak dolne i górne ograniczenie oraz wartość aktualnego przepływu. Istnieje możliwość dodawania i usuwania krawędzi. Modyfikować można również źródło i ujście sieci. Po zakończeniu edycji należy ponownie nacisnąć przycisk edit. Jeśli zmodyfikowany graf jest poprawny, zostanie ponownie narysowany, natomiast w przypadku błędów zostanie wyświetlony stosowny komunikat i będzie trzeba poprawić edytowaną sieć.  

## Walidacja poprawności systemu
### Zastosowane metody testowania
W ramach weryfikacji napisanych algorytmów zbadano wydajność oraz poprawność
kodu. W celu zbadania wydajności zmierzono czas działania algorytmów dla różnych
struktur sieci. Poprawność algorytmów zweryfikowano za pomocą testów jednostkowych.
Przeprowadzone weryfikacje obejmują algorytmy liczące minimalny, możliwy oraz
maksymalny przepływ. Wyniki przeprowadzonych testów zostały opisane w odpowiedniej pracy naukowej.

### Walidacja wydajności 
Do weryfikacji wydajności algorytmów przygotowano zestaw różnych sieci przepływowych.
Głównymi parametrami branymi pod uwagę przy testach wydajnościowych są
liczba wierzchołków oraz krawędzi. Dodatkowo struktury mają różne liczby poziomów,
aby zbadać wpływ „rozpiętości” grafu na działanie algorytmu. Przy dobieraniu sieci zastosowano
dwa sposoby łączenia wierzchołków. Pierwszy wyłączając źródło i ujście dla
każdego wierzchołka, tworzy krawędź z jednym wierzchołkiem z następnego poziomu.
Druga metoda łączy każdy wierzchołek z każdym wierzchołkiem z następnego poziomu.
Wprowadzenie tych dwóch strategi pozwoliło sprawdzić wpływ gęstości sieci na prędkość
działania algorytmów. Dla każdej krawędzi zastosowano domyślne parametry, gdzie dolne
ograniczenie wynosi 1, przepływ 0, a pojemność $|V| − 1$. Generator struktur wykorzystanych do testowania wydajności umieszczono w [PODAC_SCIEZKE].
W celu weryfikacji wydajności przeprowadzono pomiary czasowe. Testy wykonano z użyciem metody System.nanoTime() dostępnej w standardowej bibliotece języka Java.

### Walidacja poprawności algorytmów
Poprawność algorytmów została zweryfikowana za pomocą testów jednostkowych. Testy napisano z wykorzystaniem biblioteki Google Test. Przypadki testowe objęły między innymi proste i poprawne struktury, operowanie na istniejącym już przepływie, czy puszczenie przepływu w drugą stronę. Testy sprawdzały, czy wyznaczony przepływ jest faktycznie minimalny, możliwy lub maksymalny oraz czy zachowane zostały warunki poprawnego przepływu takie jak zachowanie przepływu oraz ograniczenie przepustowości*. Szczegóły dotyczące testów jednostkowych są dostępne pod ścieżką FlowCalculator/tests. 

*Warunki matematycznie definiuje się w następujący sposób:
1. Zachowanie przepływu:


   $Σ_{v : (u,v) ∈ E} f(u,v) − Σ_{v : (v,u) ∈ E} f(v,u) =$

   - $|f|,$ jeśli $u = s$
   - $0,$ jeśli $u ∈ V \ {s, t}$ 
   - $−|f|,$ jeśli $u = t$

3. Ograniczenia przepustowości:

   $l(u,v) ≤ f(u,v) ≤ c(u,v),  ∀(u,v) ∈ E.$
