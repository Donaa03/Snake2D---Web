# HOP DONG MODULE - DOC TRUOC KHI BAT DAU CODE

## 1. Quy uoc chung

- `Cell` la toa do theo O LUOI (x: 0..23, y: 0..17), khong phai toa do pixel.
- `body[0]` la DAU RAN; `length` la so dot than hien co.
- `Snake *snake` nghia la ham co the cap nhat truc tiep `snake` thong qua dia chi.
- `Game` giu trang thai, diem, thoi gian, ran va thuc an.
- Sprint: 60 giay; tam dung khong duoc tru thoi gian.
- Moi file `.c` co mot file `.h` de cung cap ham cho module khac.
- `src/main.c` quan ly vong lap raylib, doc phim, goi module; khong viet thuat toan di chuyen/diem/food trong main.

## 2. Giao dien giua cac module

TV2 (`snake.h`): `snake_reset`, `snake_queue_direction`, `snake_next_head`, `snake_hits_wall`, `snake_hits_body`, `snake_move`, `snake_occupies`.

TV3 (`food.h`): `food_spawn`, `food_is_eaten`.

TV5 (`game.h`): `game_init`, `game_start`, `game_toggle_pause`, `game_update`, `game_remaining_seconds`.

TV5 (`storage.h`): `scores_load`, `scores_record`, `scores_save`.

TV4 (`ui.h`): `ui_draw`.

TV1 (`main.c`) ket noi: menu -> game_start -> doc phim -> snake_queue_direction -> game_update -> ui_draw.

## 3. Nghiem thu

- Moi module phai build chung voi scaffold, KHONG chua loi linker/compile.
- Thu tay module va ghi case test, chụp anh output cho nhom.
- Mo Pull Request va thong bao nhom truoc khi merge.
- Neu muon doi kieu du lieu `Game`, `Snake` hay API: tao Issue, thong nhat truoc khi sua.
