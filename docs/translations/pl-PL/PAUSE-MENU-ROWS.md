# Dodawanie wiersza do menu pauzy

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · **Polski** · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Każdy mod może dodać wiersz do listy pauzy gry, a każdy jest pisany bez znajomości pozostałych. Gra ich nie koordynuje, więc wiersze działające osobno mogą się zepsuć razem: etykieta trafia na zły wiersz, dwa wiersze świecą naraz, kliknięcie otwiera ekran innego moda. Vice Patch dodaje swoje wiersze (Mods i Wyjdź z gry) tak, jak opisuje ta strona, i pozostają poprawne, gdy inne mody dodają wiersze przed nimi lub po nich. Jeśli wszystkie mody trzymają się tych samych zasad, mody, które nigdy o sobie nie słyszały, pozostają zgodne.

Adresy i przesunięcia tej wersji gry są w [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), który jest też działającym przykładem.

## Jak gra buduje listę

Za każdym otwarciem menu pauzy gra czyta opis układu: sześć wierszy (od Mapy do Ustawień), każdy z własnymi elementami potomnymi, a na końcu ukryty panel stosu. Funkcja parsera czyta opis, a chwilę później podpinane są widżety. Lista ma jeden widżet wiersza na każdy wiersz opisu.

Wiersz dodaje się, kopiując opis wiersza Ustawień funkcją kopiującą samej gry i wpinając kopię do opisu, zanim przeczyta go parser. Gra buduje, ustawia i animuje wtedy kopię jak własne wiersze. Kopia zaczyna z trzema rzeczami, które należą do Ustawień i muszą się zmienić: nazwą, etykietą i ikoną.

## Zasady

1. Wepnij kopię za ostatnim wierszem, przed panelem stosu. Na stałym miejscu, takim jak „siódmy wiersz”, stawiają swój także wszystkie inne mody. Z tego samego powodu nie wymagaj, by opis miał dokładnie siedem elementów: mogą tam już być wiersze innych modów.
2. Nadaj kopii nazwę, której nikt inny nie używa. Gra znajduje fokus i polecenia wiersza po nazwie, a kopie jednego opisu zaczynają z tą samą nazwą. Przy dwóch równych nazwach oba wiersze świecą razem. Nazwa to tekst w buforze należącym do kopii, więc nadpisz dwa ostatnie znaki znakiem `~` i literą, której nie używa żaden inny wiersz opisu. Najpierw odczytaj ich nazwy. Cyfra, jak `~1`, to pierwszy wybór wielu modów, więc unikaj cyfr.
3. Daj wierszowi własną etykietę. Etykieta to hash, którego gra szuka w tabelach tekstów. Wybierz hash spoza tabel gry i odpowiedz na niego w hooku wyszukiwania tekstu (Vice Patch używa `0x56504D00` plus numer miejsca). Ta etykieta jest też tożsamością wiersza: odtąd wiersz to ten, który ją pokazuje.
4. Znajduj swój wiersz po tym, czym jest, a nie gdzie stoi. Lista nie zawsze odpowiada opisowi wiersz w wiersz, bo inne mody mogą dodać widżety prosto do listy po jej podpięciu. Świeżo podpięta kopia nadal pokazuje etykietę Ustawień, a wiersz Ustawień samej gry stoi przed nią. Dodane wiersze to więc ostatnie, które wciąż pokazują etykietę Ustawień. Po nadaniu etykiety rozpoznawaj wiersz po niej.
5. Ustaw etykietę i ikonę po powrocie z oryginalnej funkcji podpinającej. Hooki założone przed twoim zrobiły już wtedy swoje, a to, co umieszczają na twoim wierszu, nie zostaje.
6. Przejmuj zatwierdzenie tylko na swoim wierszu. W hooku poleceń sprawdź po etykiecie, czy zaznaczony wiersz jest twój, i przekazuj każde inne polecenie bez zmian. Zaznaczony wiersz czytaj z pamięci gry (zobacz `pausemenu::selectedRow()`), a nie z położenia wskaźnika.
7. Nie ruszaj wierszy, których nie dodałeś. Żadnej etykiety, ikony, nazwy ani akcji na cudzym wierszu.
8. Zakładaj hooki z myślą o innych modach. Mody startują razem i przechwytują te same funkcje. Gdy funkcja już zaczyna się skokiem, dołącz do niego: twój hook wywołuje jako oryginał to, do czego prowadzi ten skok. Przeczytaj pierwsze 8 bajtów raz, zbuduj trampolinę z tej kopii i zapisz skok tylko, gdy bajty są nadal te same (compare-and-swap); w przeciwnym razie zacznij od nowa od tego, co tam jest. Robi to `hook::installOrChain`.
9. Jeśli sprawdzenie się nie powiedzie, niczego nie zmieniaj. Gdy bajty nie są oczekiwane albo lista lub wiersze nie zostaną znalezione, menu pauzy zostaje takie, jakie robi gra.

## Co nadal jest poza zasięgiem

Mod, który wybiera wiersz po stałym miejscu albo powtarza nazwę, może zepsuć wiersze modów robiących to samo. Trzymanie się tych zasad utrzymuje twój wiersz poprawnym w takim towarzystwie; cudzych nie naprawi.

## Sprawdzanie wiersza

Uruchom grę ze swoim modem i jednym lub kilkoma modami dodającymi wiersze. Kolejność zakładania hooków przez mody zmienia się między uruchomieniami, więc uruchom ją kilka razy. Potem sprawdź klawiaturą, myszą i padem:

- każdy wiersz pokazuje własny tekst i ikonę;
- świeci tylko jeden pasek podświetlenia naraz, a strzałki przechodzą przez wszystkie wiersze;
- każdy wiersz otwiera własny ekran, a wiersz Ustawień otwiera Ustawienia;
- log twojego moda pokazuje założone hooki i brak błędów.
