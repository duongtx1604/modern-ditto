# Modern Ditto

Giao diện hiện đại cho [Ditto](https://github.com/sabrogden/Ditto), trình quản lý clipboard trên Windows. Đây vẫn là một app Win32 nhỏ gọn: không Electron, không WebView, không có trình duyệt chạy nền.

**[⬇ Tải bản portable (ZIP, 7 MB)](https://github.com/duongtx1604/modern-ditto/releases/latest/download/ModernDitto-portable-x64.zip)** · [Các bản phát hành](https://github.com/duongtx1604/modern-ditto/releases) · [English](ReadMe.md)

Giải nén vào thư mục bất kỳ rồi chạy `Ditto.exe`. Không cần cài đặt, không cần quyền admin. Dành cho Windows 64-bit.

![Modern Ditto với theme Aqua Splash, Catppuccin Mocha và Rose Pine Dawn](docs/hero.png)

## Trước và sau

Cùng dữ liệu, cùng kích thước cửa sổ, cả hai đều để cài đặt mặc định. Ảnh thứ ba là một trong các theme mới.

![Popup của Ditto và Modern Ditto](docs/compare-popup.png)

| | Ditto | Modern Ditto |
|---|---|---|
| Tìm kiếm | Ô nhỏ ở cuối cửa sổ | Ô lớn ở trên cùng |
| Dòng clip | Nội dung và số thứ tự | Thêm thời gian đã copy và phím tắt, nền bo góc khi rê chuột và khi chọn |
| Theme, font và cỡ chữ | Trong Options hoặc hộp thoại chọn font | Trong menu **…**, thấy kết quả liền mà menu vẫn mở |
| Cửa sổ Options | Giao diện Windows tiêu chuẩn | Đổi màu theo theme đang dùng |
| Font đi kèm | Không có | 8 font, đều hỗ trợ tiếng Việt |
| RAM khi ẩn | 7,1 MB | 7,1–7,2 MB |

### Đổi giao diện ngay, không phải mở lại gì

![Thử theme, font và cỡ chữ từ menu trong khi menu vẫn mở](docs/quick-menu.gif)

Bấm **…** ở cuối popup. Theme, font, cỡ chữ, số dòng mỗi clip, độ trong suốt và ảnh thu nhỏ có hiệu lực ngay khi bấm, menu vẫn mở để bạn thử tiếp. Ưng ý thì bấm ra ngoài hoặc nhấn Esc. Các cài đặt chi tiết nằm trong **Options**.

### Gõ tới đâu tìm tới đó

![Gõ "git" vào ô tìm kiếm rồi thử bảy theme](docs/demo.gif)

### Options có thanh điều hướng bên trái

![Cửa sổ Options của Ditto và Modern Ditto](docs/compare-options.png)

### Xem trước clip

Nhấn **F3** trên một clip để xem toàn bộ nội dung.

![Khung xem trước của Ditto và Modern Ditto](docs/compare-preview.png)

> Modern Ditto là bản fork không chính thức. App gốc, bộ cài và các bản phát hành gốc nằm ở [sabrogden/Ditto](https://github.com/sabrogden/Ditto).

Giao diện có tiếng Việt: vào **Options › General › Language** rồi chọn **Vietnamese**.

Mọi tính năng của Ditto như nhóm, tìm kiếm, phím tắt, dán đặc biệt và chia sẻ qua mạng vẫn giữ nguyên. Mặc định app theo chế độ sáng/tối của Windows.

## Theme

![12 theme mới](docs/themes.png)

| Theme | Phong cách | Nguồn màu |
|---|---|---|
| Catppuccin Mocha, Catppuccin Latte | Pastel dịu, tối và sáng | [Catppuccin](https://github.com/catppuccin/catppuccin) |
| Tokyo Night | Xanh đậm, tối | [tokyonight.nvim](https://github.com/folke/tokyonight.nvim) |
| Rose Pine, Rose Pine Dawn | Hồng trầm, tối và sáng | [Rosé Pine](https://github.com/rose-pine/palette) |
| Kanagawa | Mực tàu và trắng ấm, tối | [kanagawa.nvim](https://github.com/rebelot/kanagawa.nvim) |
| Everforest, Everforest Light | Xanh lá tự nhiên, tối và sáng | [Everforest](https://github.com/sainnhe/everforest) |
| Aqua Splash, Aqua Splash Dark | Xanh lam lục, lấy cảm hứng từ màu của năm 2027 | Modern Ditto |
| Cloud Dancer | Trắng ngà ấm, lấy cảm hứng từ màu của năm 2026 | Modern Ditto |
| Midnight | Đen tuyệt đối cho màn hình OLED | Modern Ditto |

Một số màu được chỉnh nhẹ để chữ và màu nhấn có độ tương phản tối thiểu 4,5:1.

Muốn tự làm theme, hãy sao chép một file trong thư mục `Themes` rồi đổi màu.

## Font

![Cùng một popup với tám font đi kèm](docs/fonts.png)

App kèm sẵn [Inter](https://github.com/rsms/inter), [Geist](https://github.com/vercel/geist-font), [Be Vietnam Pro](https://github.com/bettergui/BeVietnamPro), [Manrope](https://github.com/googlefonts/manrope), [Nunito](https://github.com/googlefonts/nunito), [Lexend](https://github.com/googlefonts/lexend), [IBM Plex Sans](https://github.com/IBM/plex) và [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono), tất cả đều hỗ trợ tiếng Việt. Menu cũng liệt kê Segoe UI Variable, Bahnschrift và Cascadia Code nếu Windows có sẵn. Mặc định vẫn là Segoe UI. Các font này chỉ được nạp cho Modern Ditto, không cài vào Windows. Muốn dùng font khác đã cài trên máy, chọn **Font › More fonts...**

## Tốc độ

So với mã nguồn Ditto gốc tại thời điểm fork, với 5.000 clip và popup 400×480 trên một máy Windows 11. Bảng ghi trung vị thấp nhất và cao nhất qua bốn lần đo:

| | Ditto | Modern Ditto | Modern Ditto, Catppuccin Mocha và Inter |
|---|---|---|---|
| Mở popup | 73–92 ms | 75–87 ms | 80–89 ms |
| Vẽ lại danh sách | 7,1–8,0 ms | 6,5–7,2 ms | 7,5–8,1 ms |
| RAM khi ẩn | 7,1 MB | 7,1–7,2 MB | 7,1–7,2 MB |

Chênh lệch giữa các lần đo lớn hơn chênh lệch giữa các bản, nên có thể coi là nhanh ngang nhau.

## Cách dùng

1. Giải nén file tải về và chạy `Ditto.exe`. File chưa có chữ ký số nên Windows có thể hiện cảnh báo.
2. Copy như bình thường, ví dụ bằng Ctrl+C.
3. Nhấn **Ctrl + `** (phím ngay trên Tab) hoặc bấm icon ở khay hệ thống để mở popup.
4. Gõ để tìm, rồi nhấn Enter hoặc nháy đúp vào clip để dán.

Các tính năng khác xem ở [wiki của Ditto](https://github.com/sabrogden/Ditto/wiki) (tiếng Anh).

Nếu đang chạy Ditto thì hãy thoát trước, vì hai bản dùng chung phím tắt. Hai bản cũng dùng chung mục khởi động cùng Windows: nếu bấm OK trong Options của bản nào khi **Start Ditto on System Startup** đang bật, bản đó sẽ là bản khởi động cùng Windows.

## Dữ liệu ở trên máy bạn

- Không cần đăng nhập
- Không cloud
- Không thu thập dữ liệu

Clip được lưu trong một database trên máy của bạn. Như mọi app lưu lịch sử clipboard, hãy cẩn thận khi copy mật khẩu.

## Tự build

Cần Visual Studio có gói C++ desktop và MFC. File dự án yêu cầu toolset mới; nếu build bằng Visual Studio 2019, hãy truyền `v142` như dưới đây.

```powershell
msbuild CP_Main_10.sln /t:Restore /p:RestorePackagesConfig=true
msbuild CP_Main_10.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v142
```

Sau đó `make_portable.ps1` đóng gói thành một thư mục và một file ZIP trong `dist`:

```powershell
.\make_portable.ps1
```

Nếu không dùng Visual Studio 2019 Professional, hãy truyền thư mục Visual Studio của bạn qua `-VsPath`.

## Ghi công và giấy phép

Ditto do Scott Brogden, Kevin Edwards và [các cộng tác viên](https://github.com/sabrogden/Ditto/graphs/contributors) viết. Muốn ủng hộ dự án gốc, hãy [quyên góp cho Ditto](https://www.paypal.com/donate/?item_name=Donation+to+Ditto&cmd=_donations&business=sabrogden%40gmail.com&Z3JncnB0=).

Modern Ditto dùng cùng giấy phép với Ditto, xem [LICENSE](LICENSE). Các font theo SIL Open Font License, file giấy phép nằm trong [Debug/Fonts](Debug/Fonts). Màu của các theme thuộc về những dự án có link ở trên (MIT, riêng Tokyo Night: Apache 2.0).
