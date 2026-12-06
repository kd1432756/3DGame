#pragma once

#include "../UIBase/UIBase.h"

class TutorialUI : public UIBase
{
public:

	TutorialUI() : UIBase(true) {}
	~TutorialUI() override {}

	void Init() override;
	void Update() override;
	void DrawSprite() override;

	// 今のステップ表示
	void ShowStep(const std::string& text, const std::string& hint, int index, int total);

	// 達成したら出す
	void SetStepDone(bool done) { m_isStepDone = done; }

	// まとめ画面を表示
	void ShowSummary(const std::vector<std::string>& lines);
	bool IsSummary() const { return m_isSummary; }

	// スキップ
	void SetSkipEmphasis(bool emphasis) { m_skipEmphasis = emphasis; }

	// フェードアウト
	void StartFadeOut() { m_fadingOut = true; }

	// フェードアウトが終わったか
	bool IsFadeFinished() const { return m_fadeFinished; }

private:

	void DrawStep();
	void DrawSummary();

	std::string m_text;
	std::string m_hint;
	int m_index = 0;
	int m_total = 0;

	bool m_isStepDone = false;

	bool m_isSummary = false;
	std::vector<std::string> m_summaryLines;

	bool m_skipEmphasis = false;

	static constexpr float kBlinkSpeed = 2.0f;

	float m_timer = 0.0f;

	bool m_fadingOut = false;
	bool m_fadeFinished = false;
	float m_fadeAlpha = 0.0f;

	static constexpr float kFadeSpeed = 1.2f;

	static constexpr int kPanelHalfW = 560;
	static constexpr int kPanelHalfH = 70;
	static constexpr float kPanelY = 290.0f;

	static constexpr float kTextY = 310.0f;
	static constexpr float kHintY = 268.0f;

	static constexpr float kProgressX = 600.0f;
	static constexpr float kProgressY = 320.0f;

	static constexpr float kDoneY = 180.0f;

	static constexpr float kSkipX = 600.0f;
	static constexpr float kSkipY = -320.0f;
	static constexpr float kSkipHintY = -280.0f;

	static constexpr int kSummaryPanelHalfW = 520;
	static constexpr int kSummaryPanelHalfH = 300;
	static constexpr float kSummaryTitleY = 250.0f;
	static constexpr float kSummaryFirstLineY = 160.0f;
	static constexpr float kSummaryLineX = -480.0f;
	static constexpr float kSummaryLineStep = 42.0f;
	static constexpr float kSummarySkipY = -270.0f;
};
