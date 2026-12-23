# -*- coding: utf-8 -*-
import time
import re
import requests
import jieba
from bs4 import BeautifulSoup
from pycorrector import Corrector
from typing import List, Dict, Tuple

# ===================== 配置区 =====================
BASE_URL = "https://lanzhou.pbc.gov.cn"
HEADERS = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36",
    "Referer": BASE_URL,
    "Accept-Language": "zh-CN,zh;q=0.9",
}
REQUEST_INTERVAL = 2
CORRECTOR = Corrector()
ERROR_REPORT_PATH = "error_report.txt" # 改用英文文件名，彻底规避路径/文件名中文编码问题
# ==================================================

class PbcLanzhouSpider:
    def __init__(self):
        self.session = requests.Session()
        self.session.headers.update(HEADERS)
        self.error_articles = []

    def get_html(self, url: str) -> str:
        try:
            resp = self.session.get(url, timeout=15)
            resp.raise_for_status()
            resp.encoding = resp.apparent_encoding
            time.sleep(REQUEST_INTERVAL)
            return resp.text
        except Exception as e:
            print(f"页面请求失败 {url}：{str(e)}")
            return ""

    def extract_article_links(self, index_html: str) -> List[str]:
        soup = BeautifulSoup(index_html, "lxml")
        links = set()
        for a_tag in soup.find_all("a", href=True):
            href = a_tag["href"]
            if re.search(r"/2927286/\d+/index.html", href):
                full_link = href if href.startswith("http") else BASE_URL + href
                links.add(full_link)
        return list(links)

    def parse_article_detail(self, article_url: str) -> Dict:
        html = self.get_html(article_url)
        if not html:
            return {}
        soup = BeautifulSoup(html, "lxml")
        title_tag = soup.find("h1") or soup.find("h2")
        title = title_tag.get_text(strip=True) if title_tag else "无标题"
        content_div = soup.find("div", class_="content") or soup.find("div", id="zoom")
        content = ""
        if content_div:
            raw_text = content_div.get_text("\n", strip=False)
            content = re.sub(r"\n+", "\n", raw_text)
        time_match = re.search(r"\d{4}年\d{1,2}月\d{1,2}日", html)
        pub_time = time_match.group() if time_match else "未知发布时间"
        return {
            "url": article_url,
            "title": title,
            "content": content,
            "pub_time": pub_time
        }

class TextErrorChecker:
    @staticmethod
    def check_wrong_chars(text: str) -> List[Tuple[int, str, str]]:
        if not text.strip():
            return []
        result = CORRECTOR.detect(text)
        wrong_list = []
        for item in result:
            pos, wrong, right = item[0], item[1], item[2]
            wrong_list.append((pos, wrong, right))
        return wrong_list

    @staticmethod
    def check_punct_error(text: str) -> List[str]:
        error_list = []
        en_punct_pattern = re.compile(r"[\w一-?](\,|\.|\?|\!)([\w一-?])")
        for match in en_punct_pattern.finditer(text):
            error_list.append(f"中英文标点混用：{match.group(0)}")
        multi_punct = re.compile(r"[，。！？；：,.!?;]{2,}")
        for match in multi_punct.finditer(text):
            error_list.append(f"连续冗余标点：{match.group(0)}")
        quote_err = re.compile(r"[一-?]”")
        for match in quote_err.finditer(text):
            error_list.append(f"引号标点格式错误：{match.group(0)}")
        return list(set(error_list))

    @staticmethod
    def check_format_error(text: str, title: str) -> List[str]:
        format_err = []
        if re.search(r"\s{3,}", text):
            format_err.append("正文存在连续3个及以上空格")
        if re.search(r"\n\n\n", text):
            format_err.append("正文存在连续3行以上空行，排版错乱")
        if re.search(r"[，。、；：]$", title):
            format_err.append(f"标题末尾多余标点：{title[-1]}")
        if re.search(r"^\s{4,}", text, re.MULTILINE):
            format_err.append("段落开头存在大量多余缩进空格")
        return format_err

    @classmethod
    def full_check(cls, title: str, content: str) -> Dict:
        full_text = title + "。" + content
        wrong_chars = cls.check_wrong_chars(full_text)
        punct_err = cls.check_punct_error(full_text)
        format_err = cls.check_format_error(content, title)
        return {
            "has_error": len(wrong_chars) + len(punct_err) + len(format_err) > 0,
            "wrong_chars": wrong_chars,
            "punct_errors": punct_err,
            "format_errors": format_err
        }

def run_spider_and_check():
    spider = PbcLanzhouSpider()
    checker = TextErrorChecker()
    report_file = open(ERROR_REPORT_PATH, "w", encoding="utf-8")
    print("===== 开始爬取并检测央行兰州分行官网文章 =====")
    index_html = spider.get_html(BASE_URL)
    article_links = spider.extract_article_links(index_html)
    print(f"共抓取到 {len(article_links)} 篇文章链接")
    if not article_links:
        print("未抓取到文章链接，请检查页面匹配规则")
        report_file.close()
        return

    for idx, link in enumerate(article_links, 1):
        print(f"\n[{idx}/{len(article_links)}] 正在处理：{link}")
        article = spider.parse_article_detail(link)
        if not article:
            print("文章解析失败，跳过")
            continue
        title = article["title"]
        content = article["content"]
        pub_time = article["pub_time"]
        check_result = checker.full_check(title, content)
        if check_result["has_error"]:
            print(f"【发现错误】文章标题：{title}")
            spider.error_articles.append(article)
            report_file.write("=" * 80 + "\n")
            report_file.write(f"文章链接：{link}\n")
            report_file.write(f"发布时间：{pub_time}\n")
            report_file.write(f"文章标题：{title}\n")
            report_file.write("-" * 50 + "\n")
            if check_result["wrong_chars"]:
                report_file.write("【错别字检测结果】\n")
                for pos, wrong, right in check_result["wrong_chars"]:
                    report_file.write(f"位置{pos}：错字「{wrong}」→ 正确「{right}」\n")
            if check_result["punct_errors"]:
                report_file.write("\n【标点符号错误】\n")
                for err in check_result["punct_errors"]:
                    report_file.write(f"- {err}\n")
            if check_result["format_errors"]:
                report_file.write("\n【排版格式错误】\n")
                for err in check_result["format_errors"]:
                    report_file.write(f"- {err}\n")
            report_file.write("\n\n")
        else:
            print("无文本错误")

    report_file.write("=" * 80 + "\n")
    report_file.write(f"检测完成：总计{len(article_links)}篇文章，存在错误文章{len(spider.error_articles)}篇\n")
    report_file.close()
    print(f"\n===== 全部检测完成 =====")
    print(f"检测报告已保存至：{ERROR_REPORT_PATH}")
    print(f"存在文本错误文章数量：{len(spider.error_articles)}")

if __name__ == "__main__":
    run_spider_and_check()