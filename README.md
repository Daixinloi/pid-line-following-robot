# Xe dò line điều khiển PID

Dự án học tập của **Trần Quốc Đại**, sinh viên Trường Đại học Công nghệ.
Mã nguồn Arduino đọc ba cảm biến dò line số và điều chỉnh hai động cơ bằng PID.

## Chức năng trong mã nguồn

- Đọc ba đầu vào cảm biến số.
- Quy đổi tổ hợp tín hiệu cảm biến thành sai lệch so với vạch.
- Ghi nhớ hướng lệch qua các biến trạng thái trái/phải.
- Tính PID theo khoảng thời gian giữa các lần gọi.
- Điều chỉnh chiều và PWM của hai động cơ.
- Xuất trạng thái cảm biến quy đổi, thời gian và giá trị điều khiển qua Serial 9600 baud.

## Chân kết nối theo code

| Tín hiệu | Chân Arduino |
|---|---:|
| Cảm biến s1 | 2 |
| Cảm biến s2 | 4 |
| Cảm biến s3 | 6 |
| in1 | 8 |
| in2 | 9 |
| in3 | 10 |
| in4 | 11 |
| e1 PWM | 3 |
| e2 PWM | 5 |

Mã nguồn chưa xác định model board, driver và cảm biến. Cần chọn board có chân PWM phù hợp và đối chiếu cực tính cảm biến với hàm `readvalue()`.

## Mở và chạy

1. Mở `xedoline/xedoline.ino` trong Arduino IDE.
2. Chọn board và cổng phù hợp với phần cứng đang dùng.
3. Đấu nối theo bảng và kiểm tra hướng quay của hai động cơ.
4. Nạp code, mở Serial Monitor 9600 baud.
5. Hiệu chỉnh cảm biến, tốc độ nền và PID theo đường chạy thực tế.

## Tham số và chi tiết triển khai

- `kp = 29`, `ki = 0.45`, `kd = 6.9`.
- Tốc độ nền `nomal = 107`; đầu ra hai phía có các giá trị bù riêng.
- Tích phân được giới hạn trong [-50, 50]; giá trị điều khiển mỗi động cơ được giới hạn trong [-135, 250].
- Chương trình gọi `motorcontrol(right, left)`; cần đối chiếu tên biến với dây nối thực tế.

## Trạng thái và phần cần bổ sung

Code được giữ nguyên từ file cung cấp. Bản đóng gói này chưa được biên dịch hoặc thử trên phần cứng; chưa có số liệu tốc độ hoặc tỷ lệ hoàn thành đường chạy.

Khi phát triển tiếp, cần kiểm tra trường hợp `distime` bằng 0 trước phép chia trong phần đạo hàm PID. Đây là ghi chú đọc code, chưa phải kết quả thử nghiệm lỗi.

- Thời gian thực hiện: [Điền]
- Hình thức cá nhân / nhóm và đóng góp: [Điền]
- Kết quả đo, video demo và ảnh lắp ráp: [Bổ sung]
