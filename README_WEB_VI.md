# Hướng dẫn đưa Snake2D lên GitHub Pages

Bộ project này được điều chỉnh từ source `Snake2D-main (5).zip` mà nhóm đã gửi.

## Mục tiêu

- Giữ game viết bằng C11 và raylib 6.2.
- Vẫn build được bản desktop bằng CMake như trước.
- Build bản trình duyệt bằng Emscripten/WebAssembly.
- Dùng GitHub Actions để tự build và phát hành lên GitHub Pages.
- Điểm cao được lưu trong `localStorage` của từng hồ sơ trình duyệt; người dùng trên các thiết bị/hồ sơ trình duyệt khác nhau có dữ liệu riêng. Không có bảng xếp hạng chung và không cần backend/database.

## Những file đã được điều chỉnh

- `CMakeLists.txt`: thêm cấu hình build Web, đầu ra `index.html`, `index.js`, `index.wasm`.
- `src/main.c`: tách vòng lặp cập nhật/vẽ dùng chung; desktop dùng vòng lặp cũ, Web dùng `emscripten_set_main_loop`.
- `src/storage.c`: desktop tiếp tục lưu file; Web lưu điểm vào `localStorage`.
- `src/ui.c`: Web dùng font mặc định của raylib, ẩn mục EXIT không thể hoạt động trong tab trình duyệt.
- `.github/workflows/deploy-pages.yml`: tự động build và deploy lên GitHub Pages.

## A. Đưa các thay đổi vào repository hiện tại

1. Sao lưu repository hiện tại trước khi thay file.
2. Giải nén bộ project này.
3. Nếu repository hiện tại đúng cùng phiên bản source đã gửi, có thể chép các file trong thư mục `Snake2D-main` đè vào thư mục repository hiện tại (giữ nguyên thư mục `.git` của repository).
4. Nếu repository hiện tại đã có code mới hơn ZIP, **không chép đè toàn bộ project**. Chỉ chép các file đã được điều chỉnh ở danh sách phía trên và giữ lại các thay đổi mới hơn của nhóm.
5. Mở GitHub Desktop, kiểm tra thay đổi, Commit và Push lên nhánh mặc định của repository.

## B. Bật GitHub Pages

1. Mở repository trên GitHub.com.
2. Chọn **Settings** → **Pages**.
3. Ở mục **Build and deployment**, đặt **Source** thành **GitHub Actions**.
4. Không cần chọn `docs` hay `gh-pages`; workflow trong `.github/workflows/deploy-pages.yml` sẽ tự tạo file Web và deploy.

## C. Chờ website được phát hành

1. Mở tab **Actions** của repository.
2. Chọn workflow **Build and deploy Snake2D Web**.
3. Chờ cả hai job `build` và `deploy` hoàn tất màu xanh.
4. Mở **Settings** → **Pages** hoặc mở job `deploy` để lấy URL website.
5. URL dạng project site thường là `https://TEN-TAI-KHOAN.github.io/TEN-REPOSITORY/`.

Mỗi lần nhóm Push code mới lên nhánh mặc định, workflow sẽ tự build và cập nhật website.

## D. Cách chơi trên website

- Click vào khu vực game một lần để focus bàn phím.
- `1`: Classic.
- `2`: Sprint 60 giây.
- `H`: Hướng dẫn.
- `W A S D` hoặc phím mũi tên: di chuyển.
- `P` hoặc `Space`: tạm dừng/tiếp tục.
- `R`: chơi lại khi Game Over.
- `Enter`: quay lại menu theo hướng dẫn trong game.

## E. Nếu workflow bị lỗi

1. Mở **Actions** → chọn lần chạy bị lỗi.
2. Mở bước đầu tiên màu đỏ và xem log.
3. Nếu log báo thiếu quyền Pages, vào **Settings** → **Actions** → **General** và kiểm tra quyền workflow; đồng thời kiểm tra **Settings** → **Pages** đang chọn **GitHub Actions**.
4. Nếu lỗi ở bước CMake/compile, gửi toàn bộ log của bước lỗi để kiểm tra. Không tự sửa các file khác trước khi xác định đúng nguyên nhân.

## Ghi chú quan trọng

- Với GitHub Free, GitHub Pages cần repository public. Website đã phát hành sẽ công khai trên Internet; không đưa dữ liệu bí mật vào repository.
- Điểm cao lưu bằng `localStorage` nên mỗi hồ sơ trình duyệt có dữ liệu riêng; nhiều tab cùng một hồ sơ trình duyệt sẽ dùng chung điểm cao. Xóa dữ liệu trang web hoặc đổi trình duyệt/hồ sơ có thể làm mất hoặc không thấy điểm cũ.
- Đây là bản điều chỉnh dựa trên ZIP đã nhận. Nếu source mới nhất trong repository khác ZIP, cần hợp nhất các thay đổi thay vì ghi đè toàn bộ.
- Môi trường tạo file hiện tại không có Emscripten SDK để chạy thử bản WebAssembly end-to-end. Workflow sẽ thực hiện bước biên dịch thật trên GitHub Actions sau khi nhóm Push source lên.
