# Snake2D - C11 + raylib 6.2

Snake2D là trò chơi rắn 2D viết bằng C11 và raylib 6.2. Project hỗ trợ bản desktop và có thể build bản WebAssembly để chạy trên trình duyệt.

## Chức năng hiện có trong source

- Menu chọn `Classic`, `Sprint 60 giây` và màn hình hướng dẫn.
- Rắn di chuyển bằng `W A S D` hoặc phím mũi tên.
- Thức ăn được sinh ngẫu nhiên, ăn thức ăn tăng 1 điểm và kéo dài rắn.
- Kết thúc ván khi đâm tường, đâm vào thân hoặc hết giờ Sprint.
- Tạm dừng/tiếp tục bằng `P` hoặc `Space`.
- Chơi lại bằng `R`, quay về menu bằng `Enter`.
- Lưu điểm cao nhất cho hai chế độ.

Lưu ý: `food.c` hiện có thêm các hàm tiện ích về tuổi thọ/thưởng thức ăn, nhưng `game.c` chưa gọi các hàm đó; gameplay hiện tại vẫn dùng cách tính 1 điểm mỗi thức ăn.

## Build bản Desktop trên Windows

Project dùng CMake và tự tải raylib 6.2 qua FetchContent. Cần CMake 3.22 trở lên.

Có thể mở thư mục project bằng VS Code/CMake Tools hoặc Visual Studio, chọn cấu hình desktop và build target `Snake2D` như bình thường.

## Build và phát hành bản Web

Xem hướng dẫn chi tiết tại [README_WEB_VI.md](README_WEB_VI.md).

Project có workflow `.github/workflows/deploy-pages.yml` để GitHub Actions tự cài Emscripten, biên dịch C/raylib sang WebAssembly và deploy lên GitHub Pages sau mỗi lần Push lên nhánh mặc định.

## Cấu trúc chính

- `include/`: header của game.
- `src/`: logic game, rắn, thức ăn, lưu điểm và giao diện.
- `.github/workflows/deploy-pages.yml`: tự động build/deploy GitHub Pages.

## Điều khiển

| Phím | Chức năng |
|---|---|
| `1` | Chọn Classic |
| `2` | Chọn Sprint |
| `H` | Mở hướng dẫn |
| `W A S D` / phím mũi tên | Di chuyển |
| `P` / `Space` | Tạm dừng/tiếp tục |
| `R` | Chơi lại khi Game Over |
| `Enter` | Quay về menu theo trạng thái |
