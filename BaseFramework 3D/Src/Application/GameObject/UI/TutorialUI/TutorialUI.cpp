#include "TutorialUI.h"

void TutorialUI::Init()
{
	m_text = "";
	m_hint = "";
	m_description = "";
	m_index = 0;
	m_total = 0;

	m_isStepDone = false;
	m_doneTimer = 0.0f;

	m_isSummary = false;
	m_summaryLines = {};

	m_timer = 0.0f;

	m_fadingOut = false;
	m_fadeFinished = false;
	m_fadeAlpha = 0.0f;
}

void TutorialUI::Update()
{
	m_timer += DeltaTime(); 
	
	if (m_isStepDone)
	{
		m_doneTimer += DeltaTime();
	}

	if (m_fadingOut && !m_fadeFinished)
	{
		m_fadeAlpha = (std::min)(m_fadeAlpha + kFadeSpeed * DeltaTime(), 1.0f);

		if (m_fadeAlpha >= 1.0f)
		{
			m_fadeFinished = true;
		}
	}
}

void TutorialUI::ShowStep(const std::string& text, const std::string& hint,
	const std::string& description, int index, int total)
{
	m_text = text;
	m_hint = hint;
	m_description = description;
	m_index = index;
	m_total = total;

	m_isStepDone = false; 
	m_doneTimer = 0.0f;

	m_isSummary = false;
	m_summaryLines.clear();

	m_timer = 0.0f;
}

void TutorialUI::SetStepDone(bool done)
{   
	// 達成時一回だけ再生
	if (done && !m_isStepDone)
	{
		m_doneTimer = 0.0f;
	}

	m_isStepDone = done;
}

void TutorialUI::ShowSummary(const std::vector<std::string>& lines)
{
	m_summaryLines = lines;
	m_isSummary = true;

	m_isStepDone = false;
	m_doneTimer = 0.0f;

	m_timer = 0.0f;
}

void TutorialUI::DrawSprite()
{
	if (m_isSummary)
	{
		DrawSummary();
	}
	else if (!m_text.empty())
	{
		DrawStep();
	}

	if (m_fadeAlpha > 0.0f)
	{
		DrawFullScreenBox(Math::Color{ 0.0f, 0.0f, 0.0f, m_fadeAlpha });
	}
}


void TutorialUI::DrawStep()
{
	auto& sprite = KdShaderManager::Instance().m_spriteShader;

	// 画面上部のパネル
	const Math::Color panelColor{ 0.0f, 0.0f, 0.0f, 0.6f };
	sprite.DrawBox(0, static_cast<int>(kPanelY), kPanelHalfW, kPanelHalfH, &panelColor);

	// 今やること
	DrawLabel(Math::Vector2{ 0.0f, kTextY }, kWhiteColor,
		FontID::Gothic32, m_text.c_str());

	// ヒント
	const Math::Color hintColor{ 0.8f, 0.8f, 0.8f, 1.0f };
	DrawLabel(Math::Vector2{ 0.0f, kHintY }, hintColor,
		FontID::Gothic32, m_hint.c_str());

	// 進捗
	const std::string progress =
		std::to_string(m_index) + " / " + std::to_string(m_total);
	DrawLabel(Math::Vector2{ kProgressX, kProgressY }, kWhiteColor,
		FontID::Future32, progress.c_str(),
		Math::Vector2{ 1.0f, 0.5f });

	// 達成表示
	if (m_isStepDone)
	{
		const float t = (std::min)(m_doneTimer / kDoneShowTime, 1.0f);
		const float alpha = CalcFadeAlpha(t, 0.22f, 0.67f);

		// 跳ねる
		const float popT = (std::min)(m_doneTimer / kDonePopTime, 1.0f);
		float offsetY = -30.0f * (1.0f - EaseOutCubic(popT));
		offsetY += 8.0f * sinf(popT * DirectX::XM_PI);

		const float doneY = kDoneY + offsetY;

		// リング
		if (m_doneTimer < kDoneRingTime)
		{
			const float ringT = m_doneTimer / kDoneRingTime;
			const float radius = 30.0f + 80.0f * EaseOutCubic(ringT);
			const Math::Color ringColor{ 1.0f, 0.85f, 0.2f, (1.0f - ringT) * 0.8f };

			sprite.DrawCircle(0, static_cast<int>(doneY),
				static_cast<int>(radius), &ringColor, false);
		}

		// 影
		const Math::Color shadowColor{ 0.0f, 0.0f, 0.0f, alpha * 0.6f };
		DrawLabel(Math::Vector2{ 3.0f, doneY - 3.0f }, shadowColor,
			FontID::Gothic48, "クリア！");

		// 光る
		const float flash = 1.0f - popT;
		const Math::Color doneColor{
			1.0f,
			0.8f + 0.2f * flash,
			0.2f + 0.8f * flash,
			alpha };

		DrawLabel(Math::Vector2{ 0.0f, doneY }, doneColor,
			FontID::Gothic48, "クリア！");
	}

	// スキップ案内
	DrawLabel(Math::Vector2{ kSkipX, kSkipY }, kWhiteColor,
		FontID::Gothic16, "Xキー：スキップ",
		Math::Vector2{ 1.0f, 0.5f });

	// 説明パネル
	if (!m_description.empty())
	{
		const float descriptionT = (std::min)(m_timer / 0.3f, 1.0f);
		const float descriptionAlpha = EaseOutCubic(descriptionT);
		const float offsetX = -30.0f * (1.0f - descriptionAlpha);

		const Math::Color descriptionPanelColor{
			0.0f, 0.0f, 0.0f, 0.55f * descriptionAlpha
		};

		sprite.DrawBox(
			static_cast<int>(kDescriptionPanelX + offsetX),
			static_cast<int>(kDescriptionPanelY),
			kDescriptionPanelHalfW, kDescriptionPanelHalfH,
			&descriptionPanelColor);

		// 見出し
		const Math::Color descriptionTitleColor{
			1.0f, 0.85f, 0.2f, descriptionAlpha
		};

		DrawLabel(
			Math::Vector2{ kDescriptionTextX + offsetX, kDescriptionTitleY },
			descriptionTitleColor, FontID::Gothic32, "ポイント",
			Math::Vector2{ 0.0f, 0.5f });

		// 線
		const Math::Color descriptionLineColor{
			1.0f, 0.85f, 0.2f, 0.8f * descriptionAlpha
		};

		sprite.DrawBox(
			static_cast<int>(kDescriptionPanelX + offsetX),
			static_cast<int>(kDescriptionLineY),
			kDescriptionPanelHalfW - 20, 2,
			&descriptionLineColor);

		// 説明文
		const Math::Color descriptionColor{
			1.0f, 1.0f, 1.0f, descriptionAlpha
		};

		DrawLabel(
			Math::Vector2{ kDescriptionTextX + offsetX, kDescriptionTextY },
			descriptionColor, FontID::Gothic24, m_description.c_str(),
			Math::Vector2{ 0.0f, 0.5f });
	}
}

void TutorialUI::DrawSummary()
{
	if (m_summaryLines.empty())
	{
		return;
	}

	// 画面を暗く
	DrawFullScreenBox(Math::Color{ 0.0f, 0.0f, 0.0f, 0.6f });

	auto& sprite = KdShaderManager::Instance().m_spriteShader;

	// パネル
	const Math::Color panelColor{ 0.15f, 0.15f, 0.2f, 0.95f };
	sprite.DrawBox(0, 0, kSummaryPanelHalfW, kSummaryPanelHalfH, &panelColor);

	const Math::Color goldColor{ 1.0f, 0.8f, 0.2f, 1.0f };

	// 大きく表示
	DrawLabel(Math::Vector2{ 0.0f, kSummaryTitleY }, goldColor,
		FontID::Gothic64, m_summaryLines.front().c_str());

	// 行で表示
	float y = kSummaryFirstLineY;
	const size_t lineCount = m_summaryLines.size();
	for (size_t i = 1; i < lineCount; ++i)
	{
		const bool isLastLine = (i == lineCount - 1);
		const Math::Color& lineColor = isLastLine ? goldColor : kWhiteColor;

		DrawLabel(Math::Vector2{ kSummaryLineX, y }, lineColor,
			FontID::Gothic32, m_summaryLines[i].c_str(),
			Math::Vector2{ 0.0f, 0.5f });

		y -= kSummaryLineStep;
	}
}