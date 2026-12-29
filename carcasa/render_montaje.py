"""Genera vista.png con las mallas de modelo.py. Requiere Pillow."""

from math import cos, radians, sin
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from modelo import D, assembly, make_base, make_front, make_pcb_clip, make_separator, triangle_data


def camera(yaw, pitch):
    yaw, pitch = radians(yaw), radians(pitch)
    cy, sy, cp, sp = cos(yaw), sin(yaw), cos(pitch), sin(pitch)
    return np.array([[cy, 0, sy], [sp * sy, cp, -sp * cy], [-cp * sy, sp, cp * cy]])


def raster(scene, groups, yaw, pitch, width, height):
    turn = camera(yaw, pitch)
    projected = [(label, color, vertices, (vertices + (0, 0, groups[group])) @ turn.T, normals @ turn.T)
                 for label, group, color, vertices, normals in scene if group in groups]
    xy = np.concatenate([p.reshape(-1, 3)[:, :2] for _, _, _, p, _ in projected])
    minimum, maximum = xy.min(axis=0), xy.max(axis=0)
    center = (minimum + maximum) / 2
    scale = min((width - 92) / (maximum[0] - minimum[0]), (height - 32) / (maximum[1] - minimum[1]))
    rgb = np.full((height, width, 3), (244, 239, 248), np.uint8)
    depth = np.full((height, width), np.inf)
    light = np.array((-.43, .58, -1.))
    light /= np.linalg.norm(light)
    for label, tint, model, transformed, normals in projected:
        base_rgb = np.array([int(tint[i:i + 2], 16) for i in (1, 3, 5)])
        transformed[:, :, :2] = (transformed[:, :, :2] - center) * (scale, -scale) + (width / 2, height / 2)
        for original, verts, normal in zip(model, transformed, normals):
            xmin, ymin = np.maximum(0, np.floor(verts[:, :2].min(axis=0))).astype(int)
            xmax, ymax = np.minimum((width - 1, height - 1), np.ceil(verts[:, :2].max(axis=0))).astype(int)
            a, b, c = verts
            u, v = b - a, c - a
            determinant = u[0] * v[1] - u[1] * v[0]
            if abs(determinant) < 1e-8 or xmin > xmax or ymin > ymax:
                continue
            x = np.arange(xmin, xmax + 1)[None, :] + .5 - a[0]
            y = np.arange(ymin, ymax + 1)[:, None] + .5 - a[1]
            w1 = (x * v[1] - y * v[0]) / determinant
            w2 = (y * u[0] - x * u[1]) / determinant
            w0 = 1 - w1 - w2
            z = a[2] + w1 * u[2] + w2 * v[2]
            region_depth = depth[ymin:ymax + 1, xmin:xmax + 1]
            mask = (w0 >= 0) & (w1 >= 0) & (w2 >= 0) & (z < region_depth)
            region_depth[mask] = z[mask]
            pixels = rgb[ymin:ymax + 1, xmin:xmax + 1]
            color = np.clip(base_rgb * (.67 + .39 * max(0, normal @ light)), 0, 255)
            pixels[mask] = color
            if label == "Placa universal":
                xy = (w0[mask, None] * original[0] + w1[mask, None] * original[1] + w2[mask, None] * original[2])[:, :2]
                holes = ((np.mod(xy + 1.27, 2.54) - 1.27) ** 2).sum(axis=1) < .40 ** 2
                color_grid = np.tile(color, (len(holes), 1))
                color_grid[holes] *= .56
                pixels[mask] = color_grid
    return Image.fromarray(rgb)


def font(size, bold=False):
    try:
        return ImageFont.truetype("Arial Bold.ttf" if bold else "Arial.ttf", size)
    except OSError:
        return ImageFont.load_default(size=size)


def main():
    parts = assembly(D, make_front(D), make_base(D), make_pcb_clip(), make_separator(D))
    scene = [(label, group, color, *triangle_data(part)) for label, group, color, part in parts]
    panels = [
        ("Pupi armado", "Pantalla horizontal · rueda pulsable · Volver",
         {"frente": 0, "rueda": 0, "fondo": 0, "placa": 0, "separador": 0, "celda": 0}, -27, 19),
        ("Por detrás del frontal", "TFT en cuatro postes · encoder sujeto al panel",
         {"frente": 0}, 156, -18),
        ("Placa universal de 70 × 50 mm", "Cuatro presillas atornilladas a la base",
         {"fondo": 0, "placa": 0, "separador": 0}, -22, 24),
        ("Bandeja de la LiPo", "El separador se atornilla sobre la bandeja",
         {"fondo": 0, "celda": 0, "separador": -36}, -37, 22),
    ]
    result = Image.new("RGB", (1440, 1110), (253, 251, 254))
    draw = ImageDraw.Draw(result)
    draw.text((38, 28), "Montaje de Pupi", font=font(40, True), fill="#352941")
    draw.text((1400, 41), f"{D.width:g} × {D.height:g} × {D.depth:g} mm", font=font(28), fill="#5f526b", anchor="ra")
    for i, (title, caption, groups, yaw, pitch) in enumerate(panels):
        x, y = 36 + (i % 2) * 696, 94 + (i // 2) * 495
        result.paste(raster(scene, groups, yaw, pitch, 672, 385), (x, y))
        draw.text((x + 7, y + 400), title, font=font(30, True), fill="#352941")
        draw.text((x + 7, y + 438), caption, font=font(25), fill="#53465e")
    draw.text((38, 1071), "Módulos representados con medidas de referencia. La placa y la LiPo se montan en planos distintos.",
              font=font(23), fill="#5f526b")
    result.save(Path(__file__).with_name("vista.png"), optimize=True)


if __name__ == "__main__":
    main()
