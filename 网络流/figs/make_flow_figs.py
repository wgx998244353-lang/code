# -*- coding: utf-8 -*-
"""
生成《网络流入门.md》里用到的示意图。
用法: python make_flow_figs.py
输出: 同目录下的 flow-*.png
"""
import os
import math
from PIL import Image, ImageDraw, ImageFont

SS = 3          # 超采样倍数
W, H = 1000, 440
OUT = os.path.dirname(os.path.abspath(__file__))

CN_FONT = r"C:\Windows\Fonts\msyhbd.ttc"
EN_FONT = r"C:\Windows\Fonts\arialbd.ttf"

INK = (44, 50, 62)
SUB = (110, 118, 132)
BLUE = (43, 108, 176)
RED = (198, 62, 62)
GREEN = (32, 134, 84)
ORANGE = (216, 118, 30)
GRAY = (168, 174, 184)
LIGHT = (246, 247, 250)

_fonts = {}


def F(sz, cn=False):
    key = (sz, cn)
    if key not in _fonts:
        _fonts[key] = ImageFont.truetype(CN_FONT if cn else EN_FONT, int(sz * SS))
    return _fonts[key]


def bez(p, q, c, t):
    u = 1 - t
    return (u * u * p[0] + 2 * u * t * c[0] + t * t * q[0],
            u * u * p[1] + 2 * u * t * c[1] + t * t * q[1])


def dist(a, b):
    return math.hypot(a[0] - b[0], a[1] - b[1])


def trim_head(pts, center, r):
    for i, pt in enumerate(pts):
        if dist(pt, center) >= r:
            if i == 0:
                return pts
            a, b = pts[i - 1], pts[i]
            da, db = dist(a, center), dist(b, center)
            t = (r - da) / (db - da) if db != da else 0.0
            t = min(max(t, 0.0), 1.0)
            bp = (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)
            return [bp] + pts[i:]
    return pts


def mid_by_len(pts, ratio=0.5):
    total = sum(dist(pts[i], pts[i + 1]) for i in range(len(pts) - 1))
    target = total * ratio
    acc = 0.0
    for i in range(len(pts) - 1):
        seg = dist(pts[i], pts[i + 1])
        if acc + seg >= target and seg > 0:
            t = (target - acc) / seg
            return (pts[i][0] + (pts[i + 1][0] - pts[i][0]) * t,
                    pts[i][1] + (pts[i + 1][1] - pts[i][1]) * t)
        acc += seg
    return pts[-1]


class Fig:
    def __init__(self, w=W, h=H):
        self.w, self.h = w, h
        self.im = Image.new("RGB", (w * SS, h * SS), (255, 255, 255))
        self.d = ImageDraw.Draw(self.im)

    def _s(self, p):
        return (p[0] * SS, p[1] * SS)

    def title(self, text, sub=None):
        self.d.text((26 * SS, 22 * SS), text, font=F(19, True), fill=INK, anchor="lm")
        if sub:
            self.d.text((26 * SS, 52 * SS), sub, font=F(13.5, True), fill=SUB, anchor="lm")

    def band(self, x0, x1, color, label=None):
        self.d.rectangle([x0 * SS, 0, x1 * SS, self.h * SS], fill=color)
        if label:
            self.d.text(((x0 + x1) / 2 * SS, (self.h - 26) * SS), label,
                        font=F(12, True), fill=(150, 158, 170), anchor="mm")

    def node(self, p, lab, r=28, fill=(255, 255, 255), line=INK, w=2.6, sz=20):
        x, y = p
        self.d.ellipse([(x - r) * SS, (y - r) * SS, (x + r) * SS, (y + r) * SS],
                       fill=fill, outline=line, width=int(w * SS))
        self.d.text(self._s(p), lab, font=F(sz), fill=line, anchor="mm")

    def pill(self, p, s, sz, fg, bg=(255, 255, 255), cn=True):
        f = F(sz, cn)
        bb = self.d.textbbox(self._s(p), s, font=f, anchor="mm")
        pad_x, pad_y = 5 * SS, 3 * SS
        self.d.rounded_rectangle([bb[0] - pad_x, bb[1] - pad_y, bb[2] + pad_x, bb[3] + pad_y],
                                 radius=4 * SS, fill=bg)
        self.d.text(self._s(p), s, font=f, fill=fg, anchor="mm")

    def _dash(self, pts, color, width, on=9, off=6):
        pp = [self._s(q) for q in pts]
        total = sum(dist(pp[i], pp[i + 1]) for i in range(len(pp) - 1))
        pos = 0.0
        while pos < total:
            a, b = pos, min(pos + on, total)
            self._sub(pp, a, b, color, width)
            pos += on + off

    def _sub(self, pp, a, b, color, width):
        acc, chunk = 0.0, []
        for i in range(len(pp) - 1):
            seg = dist(pp[i], pp[i + 1])
            lo, hi = acc, acc + seg
            if hi < a:
                acc = hi
                continue
            if lo > b:
                break
            t0 = max(a - lo, 0) / seg if seg else 0
            t1 = min(b - lo, seg) / seg if seg else 0
            p0 = (pp[i][0] + (pp[i + 1][0] - pp[i][0]) * t0,
                  pp[i][1] + (pp[i + 1][1] - pp[i][1]) * t0)
            p1 = (pp[i][0] + (pp[i + 1][0] - pp[i][0]) * t1,
                  pp[i][1] + (pp[i + 1][1] - pp[i][1]) * t1)
            chunk.append(p0)
            chunk.append(p1)
            acc = hi
            if hi >= b:
                break
        if len(chunk) >= 2:
            self.d.line(chunk, fill=color, width=int(width * SS), joint="curve")

    def edge(self, p, q, color=BLUE, width=2.6, dash=None, label=None,
             curve=0.0, rp=30, rq=30, lab_off=(0, 0), lab_sz=15, lab_fg=None):
        pts = [p, q]
        if curve:
            mx, my = (p[0] + q[0]) / 2, (p[1] + q[1]) / 2
            dx, dy = q[0] - p[0], q[1] - p[1]
            L = math.hypot(dx, dy) or 1.0
            c = (mx - dy / L * curve, my + dx / L * curve)
            pts = [bez(p, q, c, k / 32) for k in range(33)]
        pts = trim_head(pts, p, rp)
        rr = list(reversed(pts))
        rr = trim_head(rr, q, rq)
        pts = list(reversed(rr))

        if dash:
            self._dash(pts, color, width, *dash)
        else:
            self.d.line([self._s(x) for x in pts], fill=color,
                        width=int(width * SS), joint="curve")

        tip = self._s(pts[-1])
        ang = math.atan2(pts[-1][1] - pts[-2][1], pts[-1][0] - pts[-2][0])
        s = 11 * SS
        p1 = (tip[0] - s * math.cos(ang - 0.40), tip[1] - s * math.sin(ang - 0.40))
        p2 = (tip[0] - s * math.cos(ang + 0.40), tip[1] - s * math.sin(ang + 0.40))
        self.d.polygon([tip, p1, p2], fill=color)

        if label is not None:
            m = mid_by_len(pts, 0.5)
            self.pill((m[0] + lab_off[0], m[1] + lab_off[1]), str(label),
                      lab_sz, lab_fg or color)

    def save(self, name):
        path = os.path.join(OUT, name)
        self.im.resize((self.w, self.h), Image.LANCZOS).save(path)
        print("saved", name)


S = (100, 236)
A = (455, 118)
B = (455, 354)
T = (898, 236)


def baseline(f):
    f.edge(S, A, label="5")
    f.edge(A, T, label="2")
    f.edge(S, B, label="3")
    f.edge(B, T, label="4")
    for p, l in ((S, "S"), (A, "a"), (B, "b"), (T, "T")):
        f.node(p, l)


def fig_network():
    f = Fig()
    f.title("网络 = 有向图 + 每条边一个容量",
            "S 是源点，T 是汇点；中间点进多少就必须出多少，边上数字是 cap")
    baseline(f)
    f.save("flow-1-network.png")


def fig_greedy():
    f = Fig()
    f.title("第 1 步：贪心走 S→a→b→T，灌满 1",
            "之后 S→b、a→T 都还有余量，却接不上；算法停在这里，答案 1，而正解是 2")
    f.edge(S, A, ORANGE, width=4.2, label="1", rp=30, rq=30)
    f.edge(A, B, ORANGE, width=4.2, label="1", lab_off=(-26, 0))
    f.edge(B, T, ORANGE, width=4.2, label="1")
    f.edge(S, B, BLUE, width=2.2, label="1")
    f.edge(A, T, BLUE, width=2.2, label="1")
    for p, l in ((S, "S"), (A, "a"), (B, "b"), (T, "T")):
        f.node(p, l)
    f.save("flow-2-greedy.png")


def fig_residual():
    f = Fig()
    f.title("第 1 次增广之后：残量网络",
            "S→a、a→b、b→T 都已满，不在残量网络里；红色虚线是反向边，额度＝已流量")
    f.edge(S, B, BLUE, width=3.2, label="1")
    f.edge(A, T, BLUE, width=3.2, label="1")
    f.edge(A, S, RED, width=2.8, dash=(9, 6), label="1", lab_off=(0, -17))
    f.edge(B, A, RED, width=2.8, dash=(9, 6), label="1", lab_off=(30, 0))
    f.edge(T, B, RED, width=2.8, dash=(9, 6), label="1", lab_off=(0, 17))
    for p, l in ((S, "S"), (A, "a"), (B, "b"), (T, "T")):
        f.node(p, l)
    f.save("flow-3-residual.png")


def fig_reroute():
    f = Fig()
    f.title("走完 S→b→a→T：a→b 被退回，总流量 2",
            "b→T 一刻没停过，只是里面从「a 借道的 1」换成了「b 自己的 1」")
    f.edge(A, B, GRAY, width=2.0, dash=(7, 7), label="0 已退回", lab_off=(-44, 0))
    f.edge(S, A, GREEN, width=4.0, label="1")
    f.edge(A, T, GREEN, width=4.0, label="1")
    f.edge(S, B, GREEN, width=4.0, label="1")
    f.edge(B, T, GREEN, width=4.0, label="1")
    for p, l in ((S, "S"), (A, "a"), (B, "b"), (T, "T")):
        f.node(p, l)
    f.save("flow-4-reroute.png")


def fig_layers():
    f = Fig()
    f.band(0, 285, LIGHT, "L0")
    f.band(285, 700, (240, 244, 249), "L1")
    f.band(700, 1000, LIGHT, "L2")
    f.title("Dinic 分层：只允许 L(k) → L(k+1)",
            "a→b 在同一层，被直接忽略；于是第一轮 BFS 一次就推出 2 单位")
    f.edge(S, A, BLUE, width=3.0, label="1")
    f.edge(S, B, BLUE, width=3.0, label="1")
    f.edge(A, T, BLUE, width=3.0, label="1")
    f.edge(B, T, BLUE, width=3.0, label="1")
    f.edge(A, B, GRAY, width=2.2, dash=(7, 7), label="同层，不走", lab_off=(-52, 0))
    for p, l, d in ((S, "S", "0"), (A, "a", "1"), (B, "b", "1"), (T, "T", "2")):
        f.node(p, l)
        f.pill((p[0], p[1] + 42), "dep=" + d, 11, SUB, (255, 255, 255))
    f.save("flow-5-layers.png")


if __name__ == "__main__":
    fig_network()
    fig_greedy()
    fig_residual()
    fig_reroute()
    fig_layers()
