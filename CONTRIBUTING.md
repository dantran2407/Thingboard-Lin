# Đóng góp / Contributing

Cảm ơn bạn đã quan tâm đến **ThingBotSDK**. Tài liệu này có hai phần: tiếng Việt và English.

## Tiếng Việt

### Quy trình đề xuất

1. Mở issue mô tả lỗi hoặc đề xuất tính năng nếu thay đổi có ảnh hưởng đến API hoặc hành vi phần cứng.
2. Tạo nhánh từ `main`, ví dụ `feat/imu-calibration`, `fix/ps2-timeout` hoặc `docs/readme-setup`.
3. Giữ mỗi commit tập trung vào một thay đổi; viết commit message ngắn gọn, rõ ràng (khuyến khích dạng `feat:`, `fix:`, `docs:`, `test:`, `chore:`).
4. Cập nhật mã nguồn, unit test và tài liệu liên quan trong cùng pull request.
5. Chạy kiểm tra trước khi mở pull request:

   ```bash
   pio test -e native
   pio run -e wt32c3
   ```

### Tiêu chuẩn mã nguồn

- Giữ mã nguồn C++17, không thêm thư viện phụ thuộc ở thời gian chạy nếu không thật sự cần thiết.
- Không đưa logic phần cứng hoặc đường dẫn tuyệt đối vào thư viện; cấu hình phần cứng đi qua [`src/ThingBotConfig.h`](src/ThingBotConfig.h).
- Tuân thủ `.editorconfig` (4 khoảng trắng cho C/C++/Arduino, LF, UTF-8, có newline cuối tệp).
- Chú thích API bằng tiếng Anh theo phong cách hiện có; thông báo Serial trong ví dụ dùng tiếng Việt không dấu.
- Khi sửa hành vi công khai, cập nhật cả [`README.md`](README.md) và [`README.en.md`](README.en.md), đồng thời kiểm tra [`docs/index.html`](docs/index.html) nếu nội dung tương tác bị ảnh hưởng.
- Không commit các tệp sinh tự động như `.pio/`, `compile_commands.json` hay `.vscode/c_cpp_properties.json`.

### Báo lỗi

Nêu rõ bo mạch, phiên bản SDK, cách nối dây, đoạn mã tối thiểu tái hiện lỗi và kết quả mong đợi/thực tế. Không đăng khóa bí mật, token hay thông tin riêng tư.

## English

### Suggested workflow

1. Open an issue for API or hardware-behavior changes so the design can be discussed first.
2. Create a branch from `main`, for example `feat/imu-calibration`, `fix/ps2-timeout`, or `docs/readme-setup`.
3. Keep commits focused and use concise conventional prefixes such as `feat:`, `fix:`, `docs:`, `test:`, and `chore:`.
4. Include source changes, tests, and documentation updates in the same pull request.
5. Run the checks locally before opening the pull request:

   ```bash
   pio test -e native
   pio run -e wt32c3
   ```

### Coding guidelines

- Keep the library C++17-compatible and avoid new runtime library dependencies unless they are clearly necessary.
- Keep hardware-specific details and absolute paths out of library logic; add configurable values to [`src/ThingBotConfig.h`](src/ThingBotConfig.h).
- Follow `.editorconfig` (4-space indentation for C/C++/Arduino, LF line endings, UTF-8, final newline).
- Keep public API comments in English, matching the existing style; example Serial messages are unaccented Vietnamese.
- When public behavior changes, update both [`README.md`](README.md) and [`README.en.md`](README.en.md), and update [`docs/index.html`](docs/index.html) when interactive content is affected.
- Do not commit generated local files such as `.pio/`, `compile_commands.json`, or `.vscode/c_cpp_properties.json`.

### Reporting bugs

Include the board, SDK version, wiring, a minimal reproducible sketch, and expected vs. actual behavior. Never post secrets, tokens, or private information.
