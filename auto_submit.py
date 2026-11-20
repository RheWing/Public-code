import re
import time
import requests
from bs4 import BeautifulSoup

# ================= CẤU HÌNH CỦA BẠN =================
PROBLEM_CODE = "vlak"
FILE_PATH = "Contest Quan/Hanoi/Contest 4/04_b03.cpp"
LANGUAGE_ID = "4"

# Dán 2 chuỗi Cookie lấy từ trình duyệt vào đây:
SESSION_ID = "xchylddd684hzt9o96ojvp9roidsjtcm"
CSRF_TOKEN = "tRzU45guAJGNNfZcsN7lBlBmt3E6y4akaDjfiDm4lVOBlyXjVWqFHkrC9pPqlGTr"

DELAY_BETWEEN_SUBMISSIONS = 6   # Thời gian nghỉ giữa các lần nộp (giây)
# ====================================================

BASE_URL = "https://judges.io.vn"
SUBMIT_URL = f"{BASE_URL}/problem/{PROBLEM_CODE}/submit"

session = requests.Session()
session.cookies.set("sessionid", SESSION_ID, domain="judges.io.vn")
session.cookies.set("csrftoken", CSRF_TOKEN, domain="judges.io.vn")

headers = {
    "User-Agent": "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)",
    "Referer": SUBMIT_URL,
    "X-CSRFToken": CSRF_TOKEN
}

def extract_score_and_status(soup, page_text):
    # Tìm dòng điểm số trên trang kết quả (ví dụ: Điểm: 5,00 / 5,00 hoặc 0,0 / 5,0)
    score_match = re.search(r"(?:Điểm|Tổng điểm|Points|Score)[^0-9]{0,15}(\d+[.,]?\d*)\s*/\s*(\d+[.,]?\d*)", page_text, re.IGNORECASE)
    
    earned, total = None, None
    score_str = "Chưa rõ điểm"
    if score_match:
        earned = float(score_match.group(1).replace(",", "."))
        total = float(score_match.group(2).replace(",", "."))
        score_str = f"{score_match.group(1)} / {score_match.group(2)}"

    # Tìm tất cả các mã trạng thái chấm xuất hiện trong bảng kết quả
    found_verdicts = []
    for tag in soup.find_all(["span", "td", "div", "b", "strong"]):
        txt = tag.get_text(strip=True)
        if txt in ["AC", "WA", "TLE", "MLE", "RTE", "CE", "IR", "OLE"]:
            if txt not in found_verdicts:
                found_verdicts.append(txt)

    return earned, total, score_str, found_verdicts

def submit_and_check():
    try:
        with open(FILE_PATH, "r", encoding="utf-8") as f:
            source_code = f.read()
    except FileNotFoundError:
        print(f"[-] Không tìm thấy file: {FILE_PATH}")
        return False

    res_get = session.get(SUBMIT_URL, headers=headers)
    if res_get.status_code != 200:
        print(f"[-] Lỗi truy cập (Mã {res_get.status_code}). Kiểm tra lại sessionid!")
        return True

    soup = BeautifulSoup(res_get.text, "html.parser")
    csrf_input = soup.find("input", {"name": "csrfmiddlewaretoken"})
    form_csrf = csrf_input["value"] if csrf_input else CSRF_TOKEN

    payload = {
        "csrfmiddlewaretoken": form_csrf,
        "source": source_code,
        "language": LANGUAGE_ID,
    }

    print(f"[*] Đang gửi bài {PROBLEM_CODE}...")
    res_post = session.post(SUBMIT_URL, data=payload, headers=headers)

    if "/submission/" not in res_post.url:
        print("[-] Nộp bài thất bại! Có thể bạn nộp quá nhanh hoặc sai LANGUAGE_ID.")
        return False

    submission_url = res_post.url
    print(f"[+] Đã nộp thành công! Theo dõi tại: {submission_url}")

    # Đợi máy chấm xong (tối đa 45 giây mỗi lần nộp)
    for _ in range(15):
        time.sleep(3)
        res_sub = session.get(submission_url, headers=headers)
        sub_soup = BeautifulSoup(res_sub.text, "html.parser")
        page_text = sub_soup.get_text(" ", strip=True)

        # Kiểm tra các từ khóa đang chấm của DMOJ / COPE
        if any(w in page_text for w in ["Đang chờ", "Đang chấm", "Đang chạy", "Chờ chấm", "Queued", "Grading", "Compiling", "Running"]):
            print("    -> Máy đang chấm...")
            continue

        earned, total, score_str, verdicts = extract_score_and_status(sub_soup, page_text)

        # Nếu chưa thấy cả điểm lẫn trạng thái (do trang đang tải kết quả), đợi thêm
        if earned is None and not verdicts:
            print("    -> Đang đợi cập nhật kết quả...")
            continue

        # Điều kiện AC chuẩn xác: Điểm đạt bằng điểm tối đa (> 0) HOẶC chỉ có duy nhất trạng thái AC
        is_full_score = (earned is not None and total is not None and total > 0 and earned >= total)
        is_only_ac = (len(verdicts) > 0 and set(verdicts) == {"AC"})

        verdict_display = ", ".join(verdicts) if verdicts else "Đã chấm xong"

        if is_full_score or is_only_ac:
            print(f"🎉 CHÚC MỪNG! BÀI ĐÃ AC! | Điểm: {score_str} | Trạng thái: {verdict_display}")
            return True
        else:
            print(f"[-] Chưa AC | Điểm: {score_str} | Trạng thái: {verdict_display}")
            print(f"    -> Sẽ nộp lại sau {DELAY_BETWEEN_SUBMISSIONS} giây...")
            return False

    print("[-] Quá thời gian chờ chấm, chuyển sang lần nộp tiếp theo...")
    return False

if __name__ == "__main__":
    attempt = 1
    while True:
        print(f"\n--- LẦN THỬ THỨ {attempt} ---")
        is_done = submit_and_check()
        if is_done:
            break
        attempt += 1
        time.sleep(DELAY_BETWEEN_SUBMISSIONS)
