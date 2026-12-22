#include "strings.h"
#include <cwchar>

namespace {
using vp::mods_menu::strings::Text;
struct Row { const wchar_t* prefix; Text text; };
// Keyed by the start of the locale name; the first match wins, so the specific zh variants come first.
const Text kHant = {L"螢幕濾鏡", {L"暗角", L"色彩濾鏡", L"底片顆粒", L"鏡頭效果", L"熱浪"},
    {L"螢幕暗淡的邊緣和更暗的頂部。", L"畫面上的黃綠色調。", L"遊戲某些螢幕效果加入的顆粒感。", L"遊戲某些效果加入的邊緣色散和鏡頭畸變。", L"炎熱道路和陽光下地面上的波動。"},
    L"0 移除濾鏡，10 保留遊戲原樣。", L"是", L"否", L"還原預設", L"返回", L"更新", L"啟動時檢查更新", L"遊戲啟動時檢查模組是否有新版本。關閉後完全不會連線。下次啟動遊戲時生效。"};
const Row kRows[] = {
    {L"zh-TW", kHant},
    {L"zh-Hant", kHant},
    {L"zh-HK", kHant},
    {L"zh", {L"屏幕滤镜", {L"暗角", L"色彩滤镜", L"胶片颗粒", L"镜头效果", L"热浪"},
        {L"屏幕暗淡的边缘和更暗的顶部。", L"画面上的黄绿色调。", L"游戏某些屏幕效果添加的颗粒感。", L"游戏某些效果添加的边缘色散和镜头畸变。", L"炎热道路和阳光下地面上的波动。"},
        L"0 移除滤镜，10 保留游戏原样。", L"是", L"否", L"恢复默认", L"返回", L"更新", L"启动时检查更新", L"游戏启动时检查模组是否有新版本。关闭后完全不会联网。下次启动游戏时生效。"}},
    {L"pt", {L"Filtros de tela", {L"Vinheta", L"Filtro de cor", L"Granulação", L"Efeitos de lente", L"Miragem de calor"},
        {L"As bordas escuras e o topo mais escuro da tela.", L"O tom amarelo-esverdeado sobre a imagem.", L"A granulação que alguns efeitos de tela do jogo adicionam.",
         L"Franjas de cor nas bordas e distorção de lente que alguns efeitos do jogo adicionam.", L"O tremor do ar sobre ruas quentes e o chão sob o sol."},
        L"0 remove o filtro, 10 mantém o do jogo.", L"Sim", L"Não", L"Restaurar padrão", L"Voltar", L"Atualizações", L"Verificar ao iniciar", L"Procura uma versão nova dos mods quando o jogo inicia. Desligado, nenhuma conexão é feita. Vale a partir da próxima vez que o jogo iniciar."}},
    {L"es", {L"Filtros de pantalla", {L"Viñeta", L"Filtro de color", L"Grano de película", L"Efectos de lente", L"Espejismo de calor"},
        {L"Los bordes oscuros y la parte superior más oscura de la pantalla.", L"El tono amarillo verdoso sobre la imagen.", L"El grano que añaden algunos efectos de pantalla del juego.",
         L"Franjas de color en los bordes y distorsión de lente que añaden algunos efectos del juego.", L"El destello del aire sobre las carreteras calientes y el suelo bajo el sol."},
        L"0 quita el filtro, 10 mantiene el del juego.", L"Sí", L"No", L"Restaurar valores", L"Atrás", L"Actualizaciones", L"Buscar al iniciar", L"Busca una versión nueva de los mods al iniciar el juego. Desactivado, no se hace ninguna conexión. Se aplica la próxima vez que se inicie el juego."}},
    {L"fr", {L"Filtres d'écran", {L"Vignettage", L"Filtre de couleur", L"Grain de film", L"Effets d'objectif", L"Mirage de chaleur"},
        {L"Les bords sombres et le haut plus sombre de l'écran.", L"La teinte jaune-vert sur l'image.", L"Le grain qu'ajoutent certains effets d'écran du jeu.",
         L"Les franges de couleur sur les bords et la distorsion d'objectif qu'ajoutent certains effets du jeu.", L"Le scintillement de l'air au-dessus des routes chaudes et du sol au soleil."},
        L"0 supprime le filtre, 10 garde celui du jeu.", L"Oui", L"Non", L"Valeurs par défaut", L"Retour", L"Mises à jour", L"Vérifier au démarrage", L"Cherche une nouvelle version des mods au lancement du jeu. Désactivé, aucune connexion n'est faite. Pris en compte au prochain lancement du jeu."}},
    {L"de", {L"Bildschirmfilter", {L"Vignette", L"Farbfilter", L"Filmkorn", L"Linseneffekte", L"Hitzeflimmern"},
        {L"Die dunklen Ränder und der dunklere obere Bildschirmrand.", L"Der gelbgrüne Farbstich über dem Bild.", L"Das Korn, das manche Bildeffekte des Spiels hinzufügen.",
         L"Farbsäume an den Rändern und Linsenverzerrung, die manche Effekte des Spiels hinzufügen.", L"Das Flimmern über heißen Straßen und sonnigem Boden."},
        L"0 entfernt den Filter, 10 behält den des Spiels.", L"Ja", L"Nein", L"Standard wiederherstellen", L"Zurück", L"Updates", L"Beim Start prüfen", L"Sucht beim Spielstart nach einer neuen Version der Mods. Ausgeschaltet wird keine Verbindung aufgebaut. Gilt ab dem nächsten Spielstart."}},
    {L"it", {L"Filtri dello schermo", {L"Vignettatura", L"Filtro colore", L"Grana della pellicola", L"Effetti lente", L"Foschia da calore"},
        {L"I bordi scuri e la parte alta più scura dello schermo.", L"La tinta giallo-verde sull'immagine.", L"La grana che alcuni effetti dello schermo del gioco aggiungono.",
         L"Le frange di colore ai bordi e la distorsione della lente che alcuni effetti del gioco aggiungono.", L"L'ondeggiare dell'aria sulle strade calde e sul terreno al sole."},
        L"0 rimuove il filtro, 10 mantiene quello del gioco.", L"Sì", L"No", L"Ripristina predefiniti", L"Indietro", L"Aggiornamenti", L"Controlla all'avvio", L"Cerca una nuova versione dei mod all'avvio del gioco. Se disattivato, non viene fatta nessuna connessione. Vale dal prossimo avvio del gioco."}},
    {L"pl", {L"Filtry ekranu", {L"Winieta", L"Filtr kolorów", L"Ziarno filmowe", L"Efekty obiektywu", L"Mgiełka upału"},
        {L"Ciemne brzegi i ciemniejsza górna część ekranu.", L"Żółtozielony odcień na obrazie.", L"Ziarno dodawane przez niektóre efekty ekranu w grze.",
         L"Kolorowe obwódki na brzegach i zniekształcenie obiektywu dodawane przez niektóre efekty w grze.", L"Drżenie powietrza nad gorącymi drogami i nasłonecznionym podłożem."},
        L"0 usuwa filtr, 10 zostawia filtr gry.", L"Tak", L"Nie", L"Przywróć domyślne", L"Wstecz", L"Aktualizacje", L"Sprawdzaj przy starcie", L"Szuka nowej wersji modów przy uruchomieniu gry. Po wyłączeniu nie jest nawiązywane żadne połączenie. Działa od następnego uruchomienia gry."}},
    {L"ru", {L"Экранные фильтры", {L"Виньетка", L"Цветовой фильтр", L"Зернистость", L"Эффекты объектива", L"Марево"},
        {L"Тёмные края и более тёмная верхняя часть экрана.", L"Жёлто-зелёный оттенок на картинке.", L"Зерно, которое добавляют некоторые экранные эффекты игры.",
         L"Цветная кайма по краям и искажение объектива, которые добавляют некоторые эффекты игры.", L"Дрожание воздуха над горячими дорогами и землёй на солнце."},
        L"0 убирает фильтр, 10 оставляет фильтр игры.", L"Да", L"Нет", L"Сбросить", L"Назад", L"Обновления", L"Проверять при запуске", L"Ищет новую версию модов при запуске игры. Если выключено, соединений не устанавливается совсем. Вступает в силу при следующем запуске игры."}},
    {L"tr", {L"Ekran filtreleri", {L"Vinyet", L"Renk filtresi", L"Film greni", L"Lens efektleri", L"Sıcaklık dalgalanması"},
        {L"Ekranın koyu kenarları ve daha koyu üst kısmı.", L"Görüntünün üzerindeki sarı-yeşil ton.", L"Oyunun bazı ekran efektlerinin eklediği tanecik.",
         L"Oyunun bazı efektlerinin eklediği kenarlardaki renk saçaklanması ve lens bozulması.", L"Sıcak yollar ve güneş altındaki zemin üzerindeki titreşim."},
        L"0 filtreyi kaldırır, 10 oyunun filtresini korur.", L"Evet", L"Hayır", L"Varsayılana dön", L"Geri", L"Güncellemeler", L"Açılışta denetle", L"Oyun açılırken modların yeni sürümünü arar. Kapalıyken hiç bağlantı kurulmaz. Oyun bir sonraki açılışında geçerli olur."}},
    {L"ja", {L"画面フィルター", {L"ビネット", L"カラーフィルター", L"フィルムグレイン", L"レンズエフェクト", L"陽炎"},
        {L"画面の暗い縁と、より暗い上部。", L"画像にかかる黄緑色の色合い。", L"ゲームの一部の画面エフェクトが加える粒状感。", L"ゲームの一部のエフェクトが加える、縁の色ずれとレンズの歪み。", L"熱い道路や日なたの地面の上の揺らぎ。"},
        L"0でフィルターを消し、10でゲームのままにします。", L"はい", L"いいえ", L"初期値に戻す", L"戻る", L"アップデート", L"起動時に確認", L"ゲームの起動時にMODの新しいバージョンを確認します。オフにすると通信は一切行いません。次回のゲーム起動から反映されます。"}},
    {L"ko", {L"화면 필터", {L"비네트", L"색상 필터", L"필름 그레인", L"렌즈 효과", L"아지랑이"},
        {L"화면의 어두운 가장자리와 더 어두운 위쪽.", L"화면에 씌워진 황록색 색조.", L"게임의 일부 화면 효과가 더하는 입자감.", L"게임의 일부 효과가 더하는 가장자리의 색 번짐과 렌즈 왜곡.", L"뜨거운 도로와 햇볕 아래 땅 위의 일렁임."},
        L"0은 필터 제거, 10은 게임 그대로입니다.", L"예", L"아니요", L"기본값 복원", L"뒤로", L"업데이트", L"시작할 때 확인", L"게임을 시작할 때 모드의 새 버전을 확인합니다. 끄면 어떤 연결도 하지 않습니다. 다음에 게임을 시작할 때부터 적용됩니다."}},
};
const Text kEnglish = {L"Screen filters", {L"Vignette", L"Colour filter", L"Film grain", L"Lens effects", L"Heat haze"},
    {L"The dark edges and the darker top of the screen.", L"The warm yellow-green tint over the picture.", L"The grain some of the game's screen effects add.",
     L"Colour fringes at the edges and lens distortion that some of the game's effects add.", L"The shimmer over hot roads and ground in the sun."},
    L"0 removes the filter, 10 keeps the game's.", L"Yes", L"No", L"Restore default", L"Back", L"Updates", L"Check at startup", L"Looks for a new version of the mods when the game starts. Turned off, no connection is made at all. Takes effect the next time the game starts."};
}  // namespace

namespace vp::mods_menu::strings {
const Text& get(const wchar_t* locale) {
    for (const Row& r : kRows)
        if (!_wcsnicmp(locale, r.prefix, wcslen(r.prefix))) return r.text;
    return kEnglish;
}
}  // namespace vp::mods_menu::strings
