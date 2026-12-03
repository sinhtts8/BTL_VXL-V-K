# CO3009 — Hệ thống Đèn Giao Thông 2 Tuyến Đường trên XNUCLEO-F103RB (`BTL_VXL`)

Dự án Bài tập lớn môn **Vi Xử Lý – Vi Điều Khiển (CO3009)**, Trường Đại học Bách Khoa — ĐHQG TP.HCM.

## 1. Cấu trúc thư mục
```text
BTL_VXL/
├── BTL_VXL.ioc                # Cấu hình STM32CubeMX (NUCLEO-F103RB, Debug=Serial Wire, TIM2=10ms, I2C1)
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── global.h           # Trạng thái toàn cục và chuyển chế độ an toàn
│   │   ├── scheduler.h        # Cooperative Scheduler O(1) hỗ trợ one-shot task
│   │   ├── software_timer.h   # Bộ định thời phần mềm tick 10ms
│   │   ├── button.h           # Đọc 5 nút (chống dội 30ms, nhấn giữ 1s)
│   │   ├── traffic_light.h    # Driver 2 tuyến đèn + khóa liên động chống 2 Xanh
│   │   ├── dht20.h            # Driver cảm biến DHT20 (I2C + CRC-8 + one-shot)
│   │   ├── lcd.h              # Driver LCD 16x2 I2C (tự dò 0x27/0x21/0x3F + shadow cache)
│   │   ├── fsm_automatic.h    # Máy trạng thái Tự động
│   │   ├── fsm_manual.h       # Máy trạng thái Bằng tay (pha Vàng an toàn 2s)
│   │   └── fsm_tuning.h       # Máy trạng thái Chỉnh thời gian (kiểm tra R = G + A)
│   └── Src/ ...
├── Drivers/
├── .gitignore
└── README.md
```

## 2. Kết nối phần cứng (Grove Shield trên XNUCLEO-F103RB)
| Thiết bị | Khe Grove Shield | Chân STM32 | Ghi chú |
|---|---|---|---|
| Module Đèn 1 | `D3 – D4` | `PB3 (TL1_A)`, `PB5 (TL1_B)` | Output Push-Pull |
| Module Đèn 2 | `D5 – D6` | `PB4 (TL2_A)`, `PB10 (TL2_B)` | Output Push-Pull |
| Module Nút nhấn 1 | `D7 – D8` | `PA8 (BTN_1)`, `PA9 (BTN_2)` | Input Pull-Up (`BTN 0`, `BTN 1`) |
| Module Nút nhấn 2 | `D9 – D10` | `PC7 (BTN_3)`, `PB6 (BTN_4)` | Input Pull-Up (`BTN 2`, `BTN 3`) |
| Nút USER trên mạch | – | `PC13 (B1)` | `BTN 4` (Xác nhận Lưu / Reset 5-3-2) |
| DHT20 & LCD 16x2 | Khe I2C (màu đỏ) | `PB8 (SCL)`, `PB9 (SDA)` | DHT20: `0x38`; LCD: tự dò `0x27`/`0x21`/`0x3F` |

## 3. Hướng dẫn Build và Nạp (STM32CubeIDE)
1. Giải nén / clone mã nguồn vào thư mục **không chứa dấu tiếng Việt**.
2. Mở STM32CubeIDE → **File → Open Projects from File System...** → chọn thư mục gốc chứa `BTL_VXL.ioc`.
3. Nhấn **Build (`Ctrl + B`)** để biên dịch (`0 errors`).
4. Cắm cáp USB kết nối bo mạch `XNUCLEO-F103RB` và nhấn **Run** (hoặc **Debug**) để nạp xuống mạch.

> **Lưu ý khi test thực tế ở Bước 3:** Nếu màu đèn của module giao thông bị đảo so với mặc định `(00=Tắt, 01=Xanh, 10=Vàng, 11=Đỏ)`, chỉnh lại 4 dòng `#define TL_CODE_*` trong `Core/Inc/traffic_light.h`. Nếu module nút nhấn tích cực mức cao, đổi `#define BUTTON_ACTIVE_LOW 0` trong `Core/Inc/button.h`.

## 4. Hướng dẫn vận hành
| Nút nhấn | Tự động (`AUTOMATIC`) | Bằng tay (`MANUAL`) | Chỉnh thời gian (`TUNING`) |
|---|---|---|---|
| **Nút 1 (`D7` / `BTN 0`)** | Chuyển sang **Bằng tay** | Chuyển sang **Chỉnh thời gian** | Hủy chỉnh sửa, về **Tự động** |
| **Nút 2 (`D8` / `BTN 1`)** | – | Đổi hướng (qua pha Vàng an toàn 2s) | Chọn `RED → AMBER → GREEN` |
| **Nút 3 (`D9` / `BTN 2`)** | – | Dừng khẩn cấp **ALL-RED** (Đỏ 2 tuyến) | Tăng giá trị `+1s` (giữ để tăng nhanh); **giữ đồng thời `+` & `-` ~0.8s để Lưu** |
| **Nút 4 (`D10` / `BTN 3`)** | – | – | Giảm giá trị `-1s` (giữ để giảm nhanh); **giữ đồng thời `+` & `-` ~0.8s để Lưu** |
| **Nút `USER` (`PC13` / `BTN 4`)** | Khôi phục mặc định `5s - 3s - 2s` | – | Xác nhận lưu dự phòng (kiểm tra ràng buộc `R = G + A`) |
