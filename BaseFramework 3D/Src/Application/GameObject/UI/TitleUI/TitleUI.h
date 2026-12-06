#pragma once

#include "../MenuUI/MenuUI.h"

class TitleUI : public MenuUI
{
public:
	void Init() override;
	void Update() override;
	void DrawSprite() override;

protected:

	void OnFadeOutFinished() override;

private:
	
	enum ButtonID { BtnStart, BtnTutorial, BtnExit, BtnMax };
	MenuButton m_buttons[BtnMax];

	float m_animTime = 0.0f;

	static constexpr int kTitleCharCount = 9;
	std::array<std::shared_ptr<KdTexture>, kTitleCharCount> m_titleCharTex;

	// タイトル文字
	const Math::Vector2 kTitlePos = { 0, 160 };
	const Math::Vector2 kCharTexSize = { 2400, 640 };
	const float kTitleScale = 0.35f;
	const Math::Vector2 kTitleSize = kCharTexSize * kTitleScale;
	static constexpr int kLateDrawIdx[] = { 4, 5 };

	static constexpr float kWaveStartTime = 1.0f;
	static constexpr float kWaveRampTime = 1.0f;
	static constexpr float kWaveAmplitude = 10.0f;
	static constexpr float kWaveSpeed = 0.5f;
	static constexpr float kWavePhaseStep = 0.5f;

	// 遊び方
	int  m_howToPage = 0;
	bool m_showHowTo = false;

	// 操作説明
	struct ControlInfo
	{
		std::vector<std::shared_ptr<KdTexture>> icons;
		std::string text;
	};
	std::vector<ControlInfo> m_controls;

	std::shared_ptr<KdSoundInstance> m_bgm;
};
