#include "TutorialUI.h"

void TutorialUI::Init()
{
	m_text = "";
	m_hint = "";
	m_index = 0;
	m_total = 0;

	m_isStepDone = false;

	m_isSummary = false;
	m_summaryLines = {};

	m_skipEmphasis = false;

	m_timer = 0.0f;

	m_fadingOut = false;
	m_fadeFinished = false;
	m_fadeAlpha = 0.0f;
}

void TutorialUI::Update()
{
	m_timer += DeltaTime();

	if (m_fadingOut && !m_fadeFinished)
	{
		m_fadeAlpha = (std::min)(m_fadeAlpha + kFadeSpeed * DeltaTime(), 1.0f);

		if (m_fadeAlpha >= 1.0f)
		{
			m_fadeFinished = true;
		}
	}
}

void TutorialUI::ShowStep(const std::string& text, const std::string& hint, int index, int total)
{
	m_text = text;
	m_hint = hint;
	m_index = index;
	m_total = total;

	m_isStepDone = false;

	m_isSummary = false;
	m_summaryLines.clear();

	m_skipEmphasis = false;

	m_timer = 0.0f;
}

void TutorialUI::ShowSummary(const std::vector<std::string>& lines)
{
	m_summaryLines = lines;
	m_isSummary = true;

	m_isStepDone = false;
	m_skipEmphasis = false;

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

	// 進捗（3 / 7）
	const std::string progress =
		std::to_string(m_index) + " / " + std::to_string(m_total);
	DrawLabel(Math::Vector2{ kProgressX, kProgressY }, kWhiteColor,
		FontID::Future32, progress.c_str(),
		Math::Vector2{ 1.0f, 0.5f });

	// 達成表示
	if (m_isStepDone)
	{
		const Math::Color doneColor{ 1.0f, 0.8f, 0.2f, 1.0f };
		DrawLabel(Math::Vector2{ 0.0f, kDoneY }, doneColor,
			FontID::Gothic48, "クリア！");
	}

	// スキップ案内
	DrawLabel(Math::Vector2{ kSkipX, kSkipY }, kWhiteColor,
		FontID::Gothic32, "Xキー：スキップ",
		Math::Vector2{ 1.0f, 0.5f });

	// スキップ強調（進めないときに点滅で促す）
	if (m_skipEmphasis)
	{
		const bool blinkOn = (static_cast<int>(m_timer * kBlinkSpeed) % 2) == 0;
		if (blinkOn)
		{
			const Math::Color emphasisColor{ 1.0f, 0.8f, 0.2f, 1.0f };
			DrawLabel(Math::Vector2{ 0.0f, kSkipHintY }, emphasisColor,
				FontID::Gothic32, "Xキーでスキップ");
		}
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

	// タイトル（1行目）は大きく
	DrawLabel(Math::Vector2{ 0.0f, kSummaryTitleY }, goldColor,
		FontID::Gothic64, m_summaryLines.front().c_str());

	// 2行目以降を上から順に並べる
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

	// スキップ案内
	DrawLabel(Math::Vector2{ 0.0f, kSummarySkipY }, kWhiteColor,
		FontID::Gothic32, "Xキー：スキップ");
}