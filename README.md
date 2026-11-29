# Hệ Thống Đèn Giao Thông 2 Tuyến Đường Trên Mạch XNUCLEO-F103RB

Bài tập lớn môn **Vi Xử Lý – Vi Điều Khiển (CO3009)** – Trường Đại học Bách Khoa, ĐHQG TP.HCM.

## 1. Thành viên thực hiện (Nhóm 01 - Lớp L01)

| STT | Họ và tên | MSSV | Nhiệm vụ phụ trách | Đóng góp |
| :-: | :--- | :---: | :--- | :---: |
| 1 | **Vũ Trọng Khánh** | 2211541 | Hiện thực Scheduler, chức năng đèn giao thông, module phụ trợ | 50% |
| 2 | **Nguyễn Phương Huy** | 2411236 | Thiết kế máy trạng thái, chuyển đổi giữa các chế độ hợp lý và an toàn | 50% |

---

## 2. Tổng quan hệ thống
Hệ thống điều khiển đèn giao thông cho ngã tư 2 tuyến đường trên bo mạch **XNUCLEO-F103RB (`STM32F103RBT6`)** kết hợp với **Grove Base Shield V2**:
- **Bộ lập lịch hợp tác O(1) (`scheduler.c`)**: Quản lý hàng đợi theo độ trễ tương đối, hàm cập nhật `SCH_Update()` chạy trong ngắt `TIM2` (chu kỳ `10 ms`) đạt độ phức tạp $O(1)$, hỗ trợ cả tác vụ định kỳ và tác vụ chạy 1 lần (`one-shot task`), không dùng `HAL_Delay` trong `while(1)`.
- **3 chế độ hoạt động độc lập phần cứng (`fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c`)**:
  1. **Chế độ Tự động (`AUTOMATIC`)**: Luân phiên 4 pha đèn (`RED1_GREEN2` $\rightarrow$ `RED1_AMBER2` $\rightarrow$ `GREEN1_RED2` $\rightarrow$ `AMBER1_RED2`), đếm ngược thời gian từng tuyến trên màn hình LCD 16x2.
  2. **Chế độ Bằng tay (`MANUAL`)**: Cho phép đổi pha đèn thủ công bằng Nút 2 hoặc Nút 3 giữa từ MAN_RED1_GREEN2 sang MAN_RED1_AMBER2 (Đỏ – Vàng), tiếp theo sang MAN_GREEN1_RED2 (Xanh – Đỏ), sang MAN_AMBER1_RED2 (Vàng – Đỏ), rồi quay lại MAN_RED1_GREEN2. 
  3. **Chế độ Chỉnh thời gian (`TUNING`)**: Chỉnh thời gian Đỏ, Vàng, Xanh từ `1s` đến `99s` (hỗ trợ nhấn đơn và nhấn giữ). Khi tăng/giảm đèn Vàng hoặc đèn Xanh, thời gian đèn Đỏ nháp tự động cập nhật theo công thức $\text{Đỏ} = \text{Xanh} + \text{Vàng}$ và hiển thị trực tiếp trên LCD.
- **Đo nhiệt độ, độ ẩm (`dht20.c`) & Hiển thị LCD (`lcd.c`)**: Đọc cảm biến DHT20 qua I2C1 theo 2 bước không chặn mỗi `1000 ms` và cập nhật LCD 16x2 mỗi `500 ms`.

---

## 3. Sơ đồ kết nối phần cứng

| Thiết bị | Khe Grove / Chân Arduino | Chân STM32 | Chế độ GPIO / Ngoại vi | Nhãn (User Label) |
| :--- | :---: | :---: | :---: | :---: |
| Đèn giao thông 1 – Tín hiệu A | D3 | `PB3` | Output Push-Pull | `TL1_A` |
| Đèn giao thông 1 – Tín hiệu B | D4 | `PB5` | Output Push-Pull | `TL1_B` |
| Đèn giao thông 2 – Tín hiệu A | D5 | `PB4` | Output Push-Pull | `TL2_A` |
| Đèn giao thông 2 – Tín hiệu B | D6 | `PB10` | Output Push-Pull | `TL2_B` |
| Nút nhấn 1, 2 | D7, D8 | `PA8`, `PA9` | Input Pull-Up | `BTN_1`, `BTN_2` |
| Nút nhấn 3, 4 | D9, D10 | `PC7`, `PB6` | Input Pull-Up | `BTN_3`, `BTN_4` |
| LED trạng thái trên mạch | – | `PA5`, `PC9` | Output Push-Pull | `LED_PA5`, `LED_PC9` |
| Nút USER trên mạch | – | `PC13` | Input Pull-Up | `BTN_USER` |
| Cảm biến DHT20 & LCD 16x2 | Khe I2C (`D15`, `D14`) | `PB8` (SCL), `PB9` (SDA) | `I2C1` (100 kHz, Remap) | DHT20: `0x38`, LCD: `0x21` |

### Bảng mã điều khiển đèn giao thông 2 bit
| Tín hiệu A | Tín hiệu B | Trạng thái đèn |
| :-: | :-: | :--- |
| `0` | `0` | Tắt cả 3 đèn (`OFF`) |
| `0` | `1` | Đèn Xanh sáng (`GREEN`) |
| `1` | `0` | Đèn Vàng sáng (`AMBER`) |
| `1` | `1` | Đèn Đỏ sáng (`RED`) |

---

## 4. Cấu trúc thư mục mã nguồn

```text
VXL_VDK_BTL/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── global.h
│   │   ├── scheduler.h
│   │   ├── software_timer.h
│   │   ├── button.h
│   │   ├── traffic_light.h
│   │   ├── dht20.h
│   │   ├── lcd.h
│   │   ├── fsm_automatic.h
│   │   ├── fsm_manual.h
│   │   └── fsm_tuning.h
│   ├── Src/
│   │   ├── main.c
│   │   ├── global.c
│   │   ├── scheduler.c
│   │   ├── software_timer.c
│   │   ├── button.c
│   │   ├── traffic_light.c
│   │   ├── dht20.c
│   │   ├── lcd.c
│   │   ├── fsm_automatic.c
│   │   ├── fsm_manual.c
│   │   └── fsm_tuning.c
│   └── Startup/
│       └── startup_stm32f103rbtx.s
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
├── VXL_VDK_BTL.ioc
├── STM32F103RBTX_FLASH.ld
├── .gitignore
└── README.md
```

---

## 5. Hướng dẫn Build và Vận hành

1. **Mở Project**: Mở **STM32CubeIDE** $\rightarrow$ `File` $\rightarrow$ `Open Projects from File System...` $\rightarrow$ chọn thư mục `VXL_VDK_BTL`.
2. **Build & Nạp**: Nhấn `Ctrl + B` để biên dịch, sau đó chọn `Run As` $\rightarrow$ `STM32 Cortex-M C/C++ Application` để nạp xuống mạch `XNUCLEO-F103RB`.
3. **Thao tác nút nhấn**:
   - **Nút 1 (`PA8` - Khe D7)**: Chuyển chế độ (`Tự động` $\rightarrow$ `Bằng tay` $\rightarrow$ `Chỉnh thời gian`) hoặc chọn màu đèn cần chỉnh (`Đỏ` $\rightarrow$ `Vàng` $\rightarrow$ `Xanh` $\rightarrow$ `Tự động`).
   - **Nút 2 (`PA9` - Khe D8)**: Đổi trạng thái đèn trong chế độ Bằng tay (qua pha đệm Vàng) / Tăng `+1s` trong chế độ Chỉnh thời gian (hỗ trợ nhấn giữ).
   - **Nút 3 (`PC7` - Khe D9)**: Đổi trạng thái đèn trong chế độ Bằng tay (qua pha đệm Vàng) / Giảm `-1s` trong chế độ Chỉnh thời gian (hỗ trợ nhấn giữ).
   - **Nút 4 (`PB6` - Khe D10)**: Xác nhận lưu thời gian mới trong chế độ Chỉnh thời gian và quay về chế độ Tự động.
   - **Nút USER (`PC13`)**: Thoát nhanh về chế độ Tự động hoặc khôi phục thông số mặc định (`5s - 2s - 3s`).
