#include "stdafx.h"

Editor::Editor(Config* _config)
	: WIDTH(_config->Width)
	, HEIGHT(_config->Height)
	, DOTS_WIDTH(0.7f)
	, OFFSET_X(5)
	, OFFSET_Y(5)

	, isGen(false)

	, drawR(U"0")
	, drawG(U"0")
	, drawB(U"0")
	, backR(U"255")
	, backG(U"255")
	, backB(U"255")

	, config(_config)
{
	prevSize = Window::DefaultClientSize;

	Scene::SetBackground(Color(220,248,254));

	dots = new DotInfo[WIDTH * HEIGHT];
	dotSize = (prevSize.x * DOTS_WIDTH) / WIDTH;
	for (int x = 0; x < WIDTH; x++)
	{
		for (int y = 0; y < HEIGHT; y++)
		{
			int index = (WIDTH * y) + x;
			dots[index] = DotInfo();
			dots[index].Rect = Rect(x * dotSize + OFFSET_X, y * dotSize + OFFSET_Y, dotSize);
			dots[index].Color = Color(255,255,255,255);
		}
	}

	float x0 = dotSize * (WIDTH * 0.5f) + OFFSET_X;
	centerLine = Line(x0, 0.0f, x0, dotSize * HEIGHT + (OFFSET_Y * 2.0f));

	currentColor = Palette::Black;
	backgroundColor = Palette::White;

	isFrameDraw = true;

	font = Font( FontMethod::SDF, 64);

	plateConfigs =
	{
		{U"JP 9マス幅 18x9ドット",0},
		{U"EU 9マス幅 29x7ドット",1},
	};

	LoadPlateList(config->ListType);

	plateTypeList = ListBoxState();
	for (int i = 0; i < plateItems.size(); i++)
		plateTypeList.items.push_back(plateItems[i].Label);

	plateTypeList.selectedItemIndex = 0;


	plateConfigList = ListBoxState();
	for (int i = 0; i < plateConfigs.size(); i++)
		plateConfigList.items.push_back(plateConfigs[i].Label);

	plateConfigList.selectedItemIndex = config->ListType;


	dotProgressBack = Rect(420, 12, prevSize.x - 420 - 10, 25);
	dotProgressBar = Rect(422, 14, 0, 21);
	byteProgressBack = Rect(420, 38, prevSize.x - 420 - 10, 25);
	byteProgressBar = Rect(422, 40, 0, 21);
}

Editor::~Editor()
{
	delete[] dots;
}

void Editor::LoadPlateList(int _type)
{
	switch (_type)
	{
	case 0:
		plateItems =
		{
			{ U"15度 中寄せ 下寄り",
			U"res\\mesh\\lp_18_15d_c_c.mesh",
			Texture(U"res\\preview\\15cd.png")},

			{ U"15度 端寄せ 下寄り",
			U"res\\mesh\\lp_18_15d_s_c.mesh",
			Texture(U"res\\preview\\15sd.png")},

			{ U"15度 中寄せ 下下寄り",
			U"res\\mesh\\lp_18_15d_c_d.mesh" ,
			Texture(U"res\\preview\\15cdd.png")},

			{ U"15度 端寄せ 下下寄り",
			U"res\\mesh\\lp_18_15d_s_d.mesh" ,
			Texture(U"res\\preview\\15sdd.png")},

			{ U"15度 中寄せ 中寄り",
			U"res\\mesh\\lp_18_15d_c_b.mesh" ,
			Texture(U"res\\preview\\15cb.png")},

			{ U"15度 端寄せ 中寄り",
			U"res\\mesh\\lp_18_15d_s_b.mesh" ,
			Texture(U"res\\preview\\15sb.png")},

			{ U"15度 中寄せ 半分下寄り",
			U"res\\mesh\\lp_18_15d_c_hfb.mesh" ,
			Texture(U"res\\preview\\15chfb.png")},

			{ U"15度 端寄せ 半分下寄り",
			U"res\\mesh\\lp_18_15d_s_hfb.mesh" ,
			Texture(U"res\\preview\\15shfb.png")},

			{ U" 0度 中寄せ 下寄り",
			U"res\\mesh\\lp_18_0d_c_c.mesh" ,
			Texture(U"res\\preview\\0cd.png")},

			{ U" 0度 端寄せ 下寄り",
			U"res\\mesh\\lp_18_0d_s_c.mesh" ,
			Texture(U"res\\preview\\0sd.png")},

			{ U" 5度 中寄せ 中寄り",
			U"res\\mesh\\lp_18_5d_c_b.mesh" ,
			Texture(U"res\\preview\\5cm.png")},

			{ U" 5度 端寄せ 中寄り",
			U"res\\mesh\\lp_18_5d_s_b.mesh" ,
			Texture(U"res\\preview\\5sm.png")},

			{ U" 5度 中寄せ 中上寄り",
			U"res\\mesh\\lp_18_5d_c_bt.mesh" ,
			Texture(U"res\\preview\\5cmt.png")},

			{ U" 5度 端寄せ 中上寄り", U"res\\mesh\\lp_18_5d_s_bt.mesh" ,
			Texture(U"res\\preview\\5smt.png")},
		};
		break;

	case 1:
		plateItems =
		{
			{ U"0度 中寄せ 中寄り",
			U"res\\mesh\\eu_0d_xCenter_yCenter.mesh",
			Texture(U"res\\preview\\eu_0dcc.png")},

			{ U"0度 中寄せ 下寄り",
			U"res\\mesh\\eu_0d_xCenter_yHalfBottom.mesh",
			Texture(U"res\\preview\\eu_0dchb.png")},

			{ U"0度 端寄せ 中寄り",
			U"res\\mesh\\eu_0d_xHalfSide_yCenter.mesh",
			Texture(U"res\\preview\\eu_0dhsc.png")},

			{ U"0度 端寄せ 下寄り",
			U"res\\mesh\\eu_0d_xHalfSide_yHalfBottom.mesh",
			Texture(U"res\\preview\\eu_0dhshb.png")},
		};

		break;

	default:
		break;
	}

}

void Editor::Update()
{
	auto wSize = GetWindowSize();
	if (prevSize.x != wSize.x || prevSize.y != wSize.y)
	{
		prevSize = wSize;
		OnWindowSizeChange();
	}

	if (isGen)
	{
		if (gen.DotCurrentStep > gen.DotMaxStep)
		{
			task.join();
			isGen = false;
		}
			

		return;
	}

	for (int i = 0; i < WIDTH * HEIGHT; i++)
	{
		if (dots[i].Rect.leftPressed())
		{
			dots[i].Color = currentColor;
		}
		else if (dots[i].Rect.rightPressed())
		{
			dots[i].Color = backgroundColor;
		}
	}
}

void Editor::Draw()
{
	if (isGen)
	{
		ProgressDraw();

		return;
	}

	GridDraw();
	ColorMenuDraw();
	UtilMenuDraw();
}

void Editor::GridDraw()
{
	centerLine.draw(3, Palette::Black);
	for (int i = 0; i < WIDTH * HEIGHT; i++)
	{
		dots[i].Rect.draw(dots[i].Color);
		if (isFrameDraw)
		{
			Color c = dots[i].Color;
			int ave = (c.r + c.g + c.b) * 0.333f;
			if (ave < 150)
				c = Palette::White;
			else
				c = Palette::Black;
			dots[i].Rect.drawFrame(1, c);
		}
	}
}

void Editor::ColorMenuDraw()
{
	SimpleGUI::Headline(U"描画色 (左クリック)", { dotSize * WIDTH + OFFSET_X + 10,OFFSET_Y });
	HSV c = currentColor;
	SimpleGUI::ColorPicker(c, { dotSize * WIDTH + OFFSET_X + 10,OFFSET_Y + 45 });
	currentColor = c;
	currentColor.r = ColorValueDraw(drawR, U"R:", currentColor.r, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 45);
	currentColor.g = ColorValueDraw(drawG, U"G:", currentColor.g, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 85);
	currentColor.b = ColorValueDraw(drawB, U"B:", currentColor.b, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 125);

	SimpleGUI::Headline(U"背景色 (右クリック)", { dotSize * WIDTH + OFFSET_X + 10,OFFSET_Y + 170 });
	c = backgroundColor;
	SimpleGUI::ColorPicker(c, { dotSize * WIDTH + OFFSET_X + 10,OFFSET_Y + 215 });
	backgroundColor = c;
	backgroundColor.r = ColorValueDraw(backR, U"R:", backgroundColor.r, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 220);
	backgroundColor.g = ColorValueDraw(backG, U"G:", backgroundColor.g, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 255);
	backgroundColor.b = ColorValueDraw(backB, U"B:", backgroundColor.b, dotSize * WIDTH + OFFSET_X + 165, OFFSET_Y + 295);

	if (SimpleGUI::Button(U"背景色で塗りつぶし", { dotSize * WIDTH + OFFSET_X + 50,OFFSET_Y + 380 }))
	{
		for (int i = 0; i < WIDTH * HEIGHT; i++)
		{
			dots[i].Color = backgroundColor;
		}
	}
}

int Editor::ColorValueDraw(TextEditState& _text, String _label, int _colorValue, int _x, int _y)
{
	if (_text.text.length() > 0 || _colorValue > 0)
		_text.text = Format(_colorValue);
	SimpleGUI::Headline(_label, { _x, _y });
	SimpleGUI::TextBox(_text, { _x + 40, _y + 1 }, 50, 3);
	if (_text.textChanged)
	{
		if (_text.text.length() == 0)
		{
			return 0;
		}

		for (int i = _text.text.length() - 1; i >= 0; i--)
			if (_text.text[i] < '0' || _text.text[i] > '9')
				_text.text = _text.text.removed_at(i);
		int v = std::stoi(_text.text.toWstr().c_str());
		if (v < 0)v = 0;
		if (v > 255) v = 255;
		return v;
	}
	return _colorValue;
}

void Editor::UtilMenuDraw()
{
	SimpleGUI::CheckBox(isFrameDraw, U"枠線の描画", { dotSize * WIDTH + OFFSET_X + 50,OFFSET_Y + 340 });
	SimpleGUI::ListBox(plateTypeList, { OFFSET_X , (OFFSET_Y * 2) + (dotSize * HEIGHT) }, 300, 140);

	auto item = plateItems[plateTypeList.selectedItemIndex.value()];
	item.Preview.resized(234, 156).draw(Arg::topLeft(OFFSET_X + 310, (OFFSET_Y * 2) + (dotSize * HEIGHT)));

	auto isSelected = SimpleGUI::ListBox(plateConfigList, { OFFSET_X , prevSize.y - OFFSET_Y - 64 }, 300, 64);
	if (isSelected)
	{
		config->ChangeSize(plateConfigs[plateConfigList.selectedItemIndex.value()].ListType);
	}

	if (SimpleGUI::Button(U"保存", { prevSize.x - 100, prevSize.y - 50 }, 90))
	{
		Create();
	}
}

void Editor::ProgressDraw()
{
	float dotP = (float)gen.DotCurrentStep / gen.DotMaxStep;
	double byteP = (double)gen.ByteCurrentStep / gen.ByteMaxStep;

	font(U"Dot :         /         | {:.2f}%"_fmt(dotP * 100)).draw(24, Arg::topLeft(10, 10), Palette::Black);
	font(U"Byte:               /               | {:.2f}%"_fmt(byteP * 100)).draw(24, Arg::topLeft(10, 35), Palette::Black);

	font(U"{}"_fmt(gen.DotCurrentStep)).draw(24, Arg::topRight(10 + 5 * 24, 10), Palette::Black);
	font(U"{}"_fmt(gen.DotMaxStep)).draw(24, Arg::topRight(10 + 8 * 24, 10), Palette::Black);

	font(U"{}"_fmt(gen.ByteCurrentStep)).draw(24, Arg::topRight(6 + 7 * 24, 35), Palette::Black);
	font(U"{}"_fmt(gen.ByteMaxStep)).draw(24, Arg::topRight(3 + 12 * 24, 35), Palette::Black);

	dotProgressBack.w = prevSize.x - dotProgressBack.x - 10;
	dotProgressBack.draw(Palette::Gray);
	dotProgressBar.w = (dotProgressBack.w - 4) * dotP;
	dotProgressBar.draw(Palette::Greenyellow);

	byteProgressBack.w = prevSize.x - byteProgressBack.x - 10;
	byteProgressBack.draw(Palette::Gray);
	byteProgressBar.w = (byteProgressBack.w - 4) * byteP;
	byteProgressBar.draw(Palette::Greenyellow);

	//font(U"Dot : {:>3}/{:>3} | {:.2f}%"_fmt(gen.DotCurrentStep, gen.DotMaxStep, ((float)gen.DotCurrentStep / gen.DotMaxStep) * 100)).draw(24, Arg::topLeft(10, 10), Palette::Black);
	//font(U"Byte: {:>5}/{:>5} | {:.2f}%"_fmt(gen.ByteCurrentStep, gen.ByteMaxStep, ((double)gen.ByteCurrentStep / gen.ByteMaxStep) * 100)).draw(24, Arg::topLeft(10, 35), Palette::Black);
}

void Editor::Create()
{
	int index = plateTypeList.selectedItemIndex.value();
	gen = Creator(dots, WIDTH, HEIGHT, plateItems[index].Path);
	task = gen.Generate();
	isGen = true;
}

void Editor::OnWindowSizeChange()
{
	dotSize = (prevSize.x * DOTS_WIDTH) / WIDTH;
	for (int x = 0; x < WIDTH; x++)
	{
		for (int y = 0; y < HEIGHT; y++)
		{
			int index = (WIDTH * y) + x;
			dots[index].Rect = Rect(x * dotSize + OFFSET_X, y * dotSize + OFFSET_Y, dotSize);
		}
	}

	float x0 = dotSize * (WIDTH * 0.5f) + OFFSET_X;
	centerLine = Line(x0, 0.0f, x0, dotSize * HEIGHT + (OFFSET_Y * 2.0f));
}

DotInfo* Editor::GetDot(int x, int y)
{
	return &dots[(WIDTH * y) + x];
}
