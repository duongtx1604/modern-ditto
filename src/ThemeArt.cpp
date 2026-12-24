// Not using the precompiled header, this file only needs GDI+
#include <atlstr.h>
#include "ThemeArt.h"
#include <cmath>
#include <vector>

using namespace Gdiplus;

namespace
{
	const float PI = 3.14159265f;

	float Clamp(float value) { return min(1.0f, max(0.0f, value)); }

	// From 0 to 1 between two values
	float Ramp(float value, float from, float to)
	{
		const float t = Clamp((value - from) / (to - from));
		return t * t * (3 - 2 * t);
	}

	// The same numbers on every run
	class Random
	{
	public:
		explicit Random(unsigned int seed) : m_value(seed) {}
		float Next(float from, float to)
		{
			m_value = m_value * 1103515245 + 12345;
			return from + (to - from) * ((m_value >> 16) & 0x7fff) / 32767.0f;
		}
	private:
		unsigned int m_value;
	};

	// Closed line around a point, radius(angle) in radians
	template<typename T> void Ring(Graphics &g, const Pen &pen, float x, float y, int steps, T radius)
	{
		std::vector<PointF> points(steps);
		for (int i = 0; i < steps; i++)
		{
			const float angle = i * 2 * PI / steps, r = radius(angle);
			points[i] = PointF(x + r * cos(angle), y + r * sin(angle));
		}
		g.DrawPolygon(&pen, &points[0], steps);
	}

	// Line from left to right, height(x)
	template<typename T> std::vector<PointF> Across(float w, T height)
	{
		std::vector<PointF> points;
		for (float x = -6; x <= w + 6; x += 4)
			points.push_back(PointF(x, height(x)));
		return points;
	}

	// Five soft lobes that turn a little from line to line
	void Sakura(Graphics &g, float w, float, Pen &pen)
	{
		for (int k = 0; k < 40; k++)
			Ring(g, pen, w - 84, 22, 150, [&](float a) { return (14 + k * 8.5f) * (1 + 0.2f * cos(5 * a + k * 0.13f) + 0.05f * cos(10 * a + k * 0.26f)); });
	}

	// Turned hexagons, a crystal seen from above
	void Snow(Graphics &g, float w, float, Pen &pen)
	{
		for (int k = 0; k < 46; k++)
		{
			PointF p[6];
			const float r = 6 * pow(1.095f, (float)k);
			for (int i = 0; i < 6; i++)
				p[i] = PointF(w - 88 + r * cos(i * PI / 3 + k * 0.105f), 24 + r * sin(i * PI / 3 + k * 0.105f));
			g.DrawPolygon(&pen, p, 6);
		}
	}

	// Traces of the stars in a photo with a long exposure
	void Stars(Graphics &g, float w, float, Pen &pen)
	{
		Random random(5);
		for (float r = 6; r < 460; r += random.Next(1.6f, 4.6f))
		{
			pen.SetWidth(random.Next(0.5f, 1.5f));
			const int count = r < 60 ? 2 : 4;
			for (int i = 0; i < count; i++)
				g.DrawArc(&pen, w - 96 - r, 6 - r, r * 2, r * 2, i * 360.0f / count + random.Next(0, 60), random.Next(18, 64));
		}
	}

	// A sheet of lines that turns over
	void Waves(Graphics &g, float w, float, Pen &pen)
	{
		for (int k = 0; k < 44; k++)
		{
			const std::vector<PointF> p = Across(w, [&](float x)
			{
				const float u = (x - w) / 150;
				return 40 + (k - 16) * (4.4f + 2.9f * sin(u * 1.5f + 0.4f)) + 20 * sin(u * 1.9f + k * 0.07f);
			});
			g.DrawCurve(&pen, &p[0], (int)p.size());
		}
	}

	// Growth rings of a tree
	void Maple(Graphics &g, float w, float, Pen &pen)
	{
		Random random(9);
		float r = 3;
		for (int k = 0; r < 460; k++)
		{
			r += random.Next(3.2f, 8.5f);
			pen.SetWidth(random.Next(0.6f, 1.5f));
			const float s = min(1.0f, r / 90), d = k * 0.035f;
			Ring(g, pen, w - 104, 18, 160, [&](float a) { return r * (1 + 0.10f * cos(a + 0.6f)) + s * (7 * sin(2 * a + d) + 4 * sin(3 * a - 1.4f * d + 1) + 1.8f * sin(7 * a + 2 * d)); });
		}
	}

	// Two rings on water that meet
	void Lotus(Graphics &g, float w, float, Pen &pen)
	{
		for (int i = 0; i < 2; i++)
		{
			const float x = i ? w - 196 : w - 58, y = i ? 58.0f : 8.0f;
			for (float r = 5; r < 330; r += 7.5f)
				g.DrawEllipse(&pen, x - r, y - r * 0.8f, r * 2, r * 1.6f);
		}
	}

	// Rays of light that hang from a bent line
	void Aurora(Graphics &g, float w, float, Pen &pen)
	{
		for (int layer = 0; layer < 10; layer++)
		{
			for (float x = 0; x < w; x += 2.6f)
			{
				const float u = (w - x) / 62 + layer * 1.7f;
				const float top = 14 + layer % 2 * 12 + layer / 2 * 104 + 15 * sin(u) + 7 * sin(u * 2.3f + 1), length = 34 + 26 * sin(u * 1.4f + 2) + 14 * sin(u * 5.1f);
				g.DrawLine(&pen, x + layer % 2 * 1.3f, top - length * 0.35f, x + layer % 2 * 1.3f, top + max(8.0f, length));
			}
		}
	}

	// Two sets of straight lines with a small angle between them
	void Bamboo(Graphics &g, float w, float h, Pen &pen)
	{
		for (float x = -40; x < w + 60; x += 5)
		{
			g.DrawLine(&pen, x, -10.0f, x, h + 10);
			g.DrawLine(&pen, x + 22, -10.0f, x + 22 - (h + 20) * 0.11f, h + 10);
		}
	}

	// A burst of thin rays
	void NewYear(Graphics &g, float w, float, Pen &pen)
	{
		Random random(3);
		for (int ring = 0; ring < 3; ring++)
		{
			const int count = 60 + ring * 36;
			const float from = 10.0f + ring * 62, to = 58.0f + ring * 74;
			for (int i = 0; i < count; i++)
			{
				const float a = (i + ring * 0.5f) * 2 * PI / count, r = to + random.Next(-14, 10), x = w - 92, y = 24;
				g.DrawLine(&pen, x + from * cos(a), y + from * sin(a), x + r * cos(a), y + r * sin(a));
				const float tx = x + (r + 3) * cos(a), ty = y + (r + 3) * sin(a);
				g.FillEllipse(pen.GetBrush(), tx - 1, ty - 1, 2.0f, 2.0f);
			}
		}
	}

	// Profiles of a mountain range, the front ones cover the ones behind
	void Peaks(Graphics &g, float w, float, Pen &pen)
	{
		SolidBrush clear(Color(0, 0, 0, 0));
		for (int k = 0; k < 40; k++)
		{
			const float base = 22 + k * 6.4f;
			std::vector<PointF> p = Across(w, [&](float x)
			{
				const float u = (x - w + 110) / 74 + 0.25f * sin(k * 0.7f), v = (x - w + 220) / 60 - 0.2f * sin(k * 0.5f + 1);
				const float height = 34 * exp(-u * u) * (0.75f + 0.25f * sin(k * 1.3f)) + 20 * exp(-v * v) * (0.7f + 0.3f * cos(k * 0.9f));
				return base - height * (1 + 0.22f * sin(x * 0.21f + k * 2.1f) + 0.14f * sin(x * 0.47f + k * 1.1f));
			});
			std::vector<PointF> area(p);
			area.push_back(PointF(w + 6, base + 60));
			area.push_back(PointF(-6, base + 60));
			g.SetCompositingMode(CompositingModeSourceCopy);
			g.FillPolygon(&clear, &area[0], (int)area.size());
			g.SetCompositingMode(CompositingModeSourceOver);
			g.DrawLines(&pen, &p[0], (int)p.size());
		}
	}

	// How much of the lines is visible at a place
	float GetStrength(float x, float y, float w, float h, float headerBottom, ThemeArt::Layer layer)
	{
		if (layer != ThemeArt::LAYER_WINDOW)
			return (layer == ThemeArt::LAYER_SELECTED ? 0.44f : 0.3f) * Ramp(x, w * 0.34f, w * 0.8f) * (1 - 0.55f * Ramp(x, w - 110, w - 60));

		const float dx = w - 60 - x, dy = y - 10;
		const float corner = 1 - Ramp(sqrt(dx * dx + dy * dy), 40, 330);
		//almost nothing behind the clips
		const float header = 0.85f - 0.8f * Ramp(y, headerBottom - 28, headerBottom + 10);
		const float footer = 0.34f * Ramp(y, h - 60, h) * Ramp(x, w * 0.1f, w);
		return max(corner * header, footer);
	}
}

namespace ThemeArt
{
	void DrawLines(Bitmap &lines, float scale, const Style &style)
	{
		Graphics graphics(&lines);
		graphics.SetSmoothingMode(SmoothingModeAntiAlias);
		graphics.SetPixelOffsetMode(PixelOffsetModeHalf);
		graphics.ScaleTransform(scale, scale);
		const float w = lines.GetWidth() / scale, h = lines.GetHeight() / scale;

		const Color from(255, GetRValue(style.color1), GetGValue(style.color1), GetBValue(style.color1));
		const Color to(255, GetRValue(style.color2), GetGValue(style.color2), GetBValue(style.color2));
		LinearGradientBrush brush(PointF(w + 10, 0), PointF(w - 300, 110), from, to);
		brush.SetWrapMode(WrapModeTileFlipXY);
		Pen pen(&brush, 0.9f);

		const struct { LPCWSTR name; void(*draw)(Graphics &, float, float, Pen &); } drawings[] = {
			{ L"sakura", Sakura }, { L"snow", Snow }, { L"stars", Stars }, { L"waves", Waves }, { L"maple", Maple },
			{ L"lotus", Lotus }, { L"aurora", Aurora }, { L"bamboo", Bamboo }, { L"newyear", NewYear }, { L"peaks", Peaks } };
		for (int i = 0; i < _countof(drawings); i++)
		{
			if (style.name == drawings[i].name)
				drawings[i].draw(graphics, w, h, pen);
		}
	}

	void Compose(Bitmap &lines, Bitmap &target, float scale, COLORREF background, const Style &style, Layer layer)
	{
		const int width = lines.GetWidth(), height = lines.GetHeight();
		const float w = width / scale, h = height / scale;
		Rect all(0, 0, width, height);
		BitmapData from, to;
		if (lines.LockBits(&all, ImageLockModeRead, PixelFormat32bppPARGB, &from) != Ok)
			return;
		if (target.LockBits(&all, ImageLockModeWrite, PixelFormat32bppRGB, &to) == Ok)
		{
			const float back[] = { (float)GetBValue(background), (float)GetGValue(background), (float)GetRValue(background) };
			const float glow[] = { (float)GetBValue(style.color1), (float)GetGValue(style.color1), (float)GetRValue(style.color1) };
			for (int py = 0; py < height; py++)
			{
				const BYTE *in = (const BYTE *)from.Scan0 + py * from.Stride;
				BYTE *out = (BYTE *)to.Scan0 + py * to.Stride;
				for (int px = 0; px < width; px++, in += 4, out += 4)
				{
					const float x = px / scale, y = py / scale;
					const float strength = GetStrength(x, y, w, h, style.header, layer);
					//a soft light behind the lines
					const float dx = (w - 40 - x) / 300, dy = y / 210;
					const float light = layer == LAYER_WINDOW ? 0.15f * (1 - Ramp(sqrt(dx * dx + dy * dy), 0, 1)) : 0.08f * Ramp(x, w * 0.3f, w);
					const float cover = 1 - in[3] / 255.0f * strength;
					for (int i = 0; i < 3; i++)
						out[i] = (BYTE)((back[i] + (glow[i] - back[i]) * light) * cover + in[i] * strength + 0.5f);
					out[3] = 255;
				}
			}
			target.UnlockBits(&to);
		}
		lines.UnlockBits(&from);
	}
}
