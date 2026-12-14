#include "TitleUI.h"

#include "../../../Scene/SceneManager.h"
#include "../../../Scene/CameraManager/CameraManager.h"
#include "../../../Scene/GameScene/GameScene.h"

void TitleUI::Init()
{
	MenuUI::Init();

	for (int i = 0; i < kTitleCharCount; ++i)
	{
		char path[128];
		snprintf(path, sizeof(path), "Asset/Textures/Title/title_%02d.png", i);
		m_titleCharTex[i] = LoadTexture(path);
	}

	m_buttons[BtnStart] = { Math::Vector2{ 0.0f,  -80.0f }, Math::Vector2{ 190.0f, 50.0f }, " Play",  FontID::FutureNormal64 };
	m_buttons[BtnTutorial] = { Math::Vector2{ 0.0f, -180.0f }, Math::Vector2{ 360.0f, 50.0f }, " Tutorial", FontID::FutureNormal64 };
	m_buttons[BtnExit] = { Math::Vector2{ 0.0f, -280.0f }, Math::Vector2{ 160.0f, 50.0f }, " Quit",   FontID::FutureNormal64 };

	auto load = [](const char* name)
		{
			return LoadTexture(std::string("Asset/Textures/UI/Key/") + name);
		};

	// 操作説明
	m_controls =
	{
		{ { load("keyboard_w.png"), load("keyboard_a.png"), load("keyboard_s.png"), load("keyboard_d.png") }, "移動" },
		{ { load("mouse_outline.png") }, "視点" },
		{ { load("keyboard_1.png"), load("keyboard_2.png"), load("keyboard_3.png") }, "アイテム選択" },
		{ { load("keyboard_e.png") }, "アイテムを拾う" },
		{ { load("keyboard_g.png") }, "アイテムを捨てる" },
		{ { load("keyboard_f.png") },	 "妨害" },
		{ { load("keyboard_r.png") },	 "警察に通報" },
		{ { load("mouse_left_outline.png") }, "修復・スキルチェック" },
		{ { load("mouse_right_outline.png") }, "中断" },
		{ { load("keyboard_w.png"), load("keyboard_a.png"), load("keyboard_s.png"), load("keyboard_d.png") }, "スキルチェック（方向入力）" },
	};

	m_bgm = KdAudioManager::Instance().Play("Asset/Sound/BGM/TitleBGM.wav", true);
	if (m_bgm)
	{
		m_bgm->SetVolume(0.3f);

		SetFadeBgm(m_bgm, 0.3f);
	}
}

void TitleUI::OnFadeOutFinished()
{
	// ロードを始める
	SceneManager::Instance().SetNextScene(SceneManager::SceneType::Loading);
}

void TitleUI::Update()
{
	if (IsFadingOut())
	{
		UpdateFade();
		return;
	}

	m_animTime += 0.1f;

	UpdateMouse();

	if (m_showHowTo)
	{
		if (IsClickTriggered())
		{
			m_howToPage++;
			if (m_howToPage >= 2)
			{
				m_howToPage = 0;
				m_showHowTo = false;
			}
		}
		return;
	}

	UpdateHover(m_buttons);

	const bool trigger = IsClickTriggered();

	if (trigger && m_buttons[BtnStart].hover)
	{
		SceneManager::Instance().SetStage(SceneManager::StageType::Stage1);
		SceneManager::Instance().SetSceneScale(0.2f);

		// 初回はチュートリアルから始める
		if (!SceneManager::Instance().IsTutorialCompleted())
		{
			SceneManager::Instance().SetStage(SceneManager::StageType::Stage3);
			SceneManager::Instance().SetSceneScale(0.5f);

			SceneManager::Instance().SetRequestTutorial(true);
		}

		StartFadeOut();
		return;
	}

	if (trigger && m_buttons[BtnTutorial].hover)
	{
		// チュートリアルから始める
		SceneManager::Instance().SetStage(SceneManager::StageType::Stage3);
		SceneManager::Instance().SetSceneScale(0.5f);

		SceneManager::Instance().SetRequestTutorial(true);
		StartFadeOut();
		return;
	}

	if (trigger && m_buttons[BtnExit].hover)
	{
		Application::Instance().End();
		return;
	}
}

void TitleUI::DrawSprite()
{
	auto& sprite = KdShaderManager::Instance().m_spriteShader;

	float waveRate = (m_animTime - kWaveStartTime) / kWaveRampTime;
	waveRate = std::clamp(waveRate, 0.0f, 1.0f);

	// タイトル文字描画
	auto drawChar = [&](int i) {
			const float s = sinf(m_animTime * kWaveSpeed - i * kWavePhaseStep) * 0.5f + 0.5f;
			const float wave = s * kWaveAmplitude * waveRate;

			sprite.DrawTex(
				m_titleCharTex[i],
				static_cast<int>(kTitlePos.x), static_cast<int>(kTitlePos.y + wave),
				static_cast<int>(kTitleSize.x), static_cast<int>(kTitleSize.y),
				nullptr, nullptr, Math::Vector2{ 0.5f, 0.5f });
	};

	// 後から判定
	auto isLate = [](int i) {
			for (int late : kLateDrawIdx)
			{
				if (i == late) return true;
			}
			return false;
	};

	for (int i = 0; i < kTitleCharCount; ++i)
	{
		if (!isLate(i)) drawChar(i);
	}

	for (int late : kLateDrawIdx)
	{
		drawChar(late);
	}

	// ボタン
	DrawButtons(m_buttons);

	// ライン
	for (int i = 0; i < BtnMax; ++i)
	{
		const auto& b = m_buttons[i];

		const float width = b.size.x * (b.hover ? 1.15f : 1.0f);
		const Math::Color color = b.hover
			? Math::Color{ 1.0f, 0.55f, 0.1f, 1.0f }
		: Math::Color{ 1.0f, 1.0f, 1.0f, 0.5f };

		sprite.DrawBox(
			static_cast<int>(b.pos.x),
			static_cast<int>(b.pos.y - 40.0f),
			static_cast<int>(width * 0.5f),
			1,
			&color);
	}

	if (m_showHowTo)
	{
		// 背景を暗く
		DrawFullScreenBox(Math::Color{ 0.0f, 0.0f, 0.0f, 0.75f });

		// 遊び方
		Math::Color panelColor = { 0.15f, 0.15f, 0.2f, 0.95f };
		sprite.DrawBox(0, 0, 520, 300, &panelColor);

		DrawLabel(Math::Vector2{ 0.0f, 250.0f },
			Math::Color{ 1.0f, 0.8f, 0.2f, 1.0f },
			FontID::Gothic64,
			(m_howToPage == 0) ? "遊び方" : "操作方法");

		if (m_howToPage == 0)
		{
			// ---- 1ページ目：ルール ----
			static const char* rules[] =
			{
				"朝から夜までの約5分間、街の壊れた物を直してスコアを稼ごう！",
				"1. 中央エリアでアイテムを拾おう（最大3個まで持てる）",
				"2. 壊された物を見つけて、合うアイテムで修復しよう",
				"3. 壊している最中のご近所さんは、妨害して足止めできる",
				"4. 修復の成功でスコア獲得！ スキルチェックの成績で変わる",
				"5. 壊されたばかりの物を直すところを警察に見られると、",
				"    疑われて交番へ連行。危険なアイテムも没収！",
				"6. 通報で警察を呼んで、犯人を捕まえてもらおう",
				"※ 修復中はミニゲーム（スキルチェック）が発生"
			};

			float y = 160.0f;
			for (const char* line : rules)
			{
				DrawLabel(Math::Vector2{ -480.0f, y }, kWhiteColor,
					FontID::Gothic32, line, Math::Vector2{ 0.0f, 0.5f });
				y -= 42.0f;
			}
		}
		else
		{
			// ---- 2ページ目：操作方法 ----
			const float iconSize = 38.0f;
			const float iconStep = 42.0f;
			float y = 160.0f;

			for (const auto& info : m_controls)
			{
				float x = -440.0f;
				for (const auto& icon : info.icons)
				{
					sprite.DrawTex(
						icon,
						static_cast<int>(x), static_cast<int>(y),
						static_cast<int>(iconSize), static_cast<int>(iconSize),
						nullptr, &kWhiteColor, Math::Vector2{ 0.0f, 0.5f });
					x += iconStep;
				}

				DrawLabel(Math::Vector2{ -210.0f, y }, kWhiteColor,
					FontID::Gothic32, info.text.c_str(), Math::Vector2{ 0.0f, 0.5f });

				y -= 42.0f;
			}
		}

		DrawLabel(Math::Vector2{ 0.0f, -270.0f }, kWhiteColor,
			FontID::Gothic32,
			(m_howToPage == 0) ? "クリックで次へ" : "クリックで閉じる");
	}

	DrawPointer();

	// フェードアウト
	DrawFadeOverlay();
}
