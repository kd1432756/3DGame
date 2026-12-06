#pragma once

#include "../../Scene/SceneManager.h"

class Player;
class Neighbor;
class Police;
class TutorialUI;
class InteractiveObject;
class Flower;
class WoodenFence;
class PaintCan;
class Faucet;

class TutorialController : public KdGameObject
{
public:

	// ステップID
	enum StepId
	{
		StepMove = 0,       // 1：移動・視点
		StepPickTape,       // 2：テープを拾う
		StepRepairFlower,   // 3：花を修復する
		StepRepairFence,    // 4：フェンスを直す
		StepReport,         // 5：通報する
		StepDeliver,        // 6：危険物を届ける
		StepSummary,        // 7：まとめ → 本編開始
		StepCount
	};

	// ステップ
	struct TutorialStep
	{
		std::string text;                 // テキスト
		std::string hint;                 // ヒント
		std::string strongHint;           // 詳しいヒント
		float timeoutSeconds = 0.0f;      // 0 = なし。詰まり防止のフォールバック用
	};

	TutorialController()
	{
		m_updateGroup = UpdateGroup::Always;
	}
	~TutorialController() override {}

	void Init() override;
	void Update() override;

	void StartTutorial();
	void SkipTutorial();
	bool IsFinished() const { return m_isFinished; }

	void SetPlayer(const std::shared_ptr<Player>& player) { m_wpPlayer = player; }

	// NPCをセット
	void SetNeighbor(const std::shared_ptr<Neighbor>& neighbor);
	void SetPolice(const std::shared_ptr<Police>& police);

	void SetUI(const std::shared_ptr<TutorialUI>& ui) { m_wpUI = ui; }

private:

	void BuildSteps();
	void EnterStep(int index);
	void UpdateCurrentStep();
	void AdvanceStep();
	void FinishTutorial();
	void ShowCurrentStep(bool strongHint);

	// 最初に実行
	void OnEnterStep(int stepId);

	// 最後に実行
	void OnExitStep(int stepId);

	// 達成条件
	bool IsCurrentStepDone();

	// 探す処理
	template<class T>
	std::shared_ptr<T> FindNearestObject(const Math::Vector3& fromPos, bool skipDamaged)
	{
		std::shared_ptr<T> nearestObject = nullptr;
		float nearestDistance = FLT_MAX;

		auto objects = SceneManager::Instance().FindObjects<T>();

		for (auto& obj : objects)
		{
			if (!obj) continue;
			if (skipDamaged && obj->IsDamaged()) continue;

			float dist = (fromPos - obj->GetPos()).Length();

			if (dist < nearestDistance)
			{
				nearestDistance = dist;
				nearestObject = obj;
			}
		}

		return nearestObject;
	}

	// アイテムがあるか
	bool HasItem(const std::shared_ptr<Player>& player, const std::string& itemPath);

	// 通報時のNeighbor
	std::shared_ptr<Neighbor> GetActorNeighbor() const;

	// アイテムパス
	static constexpr const char* kTapeItemPath = "Asset/Items/Tape.item";
	static constexpr const char* kWrenchItemPath = "Asset/Items/Wrench.item";

	std::vector<TutorialStep> m_steps;
	int m_currentStep = 0;
	bool m_isFinished = false;
	bool m_isStarted = false;
	float m_stepTimer = 0.0f;

	// 達成表示の待ち時間
	float m_stepDoneDelay = 0.0f;
	static constexpr float kStepDoneDelay = 0.9f;

	bool m_strongHintShown = false;
	bool m_skipEmphasisShown = false;

	bool m_isFinishing = false;

	std::weak_ptr<Player> m_wpPlayer;
	std::vector<std::shared_ptr<Neighbor>> m_neighbors;
	std::vector<std::shared_ptr<Police>> m_police;
	std::weak_ptr<TutorialUI> m_wpUI;

	// ステップ1：開始位置
	Math::Vector3 m_step1StartPos = Math::Vector3::Zero;

	// ステップ3 / 4：入ったときの修復回数
	int m_step3BaseRepairCount = 0;
	int m_step4BaseRepairCount = 0;

	// ステップ5：通報回数・蛇口
	int m_step5BaseReportCount = 0;
	float m_step5RetryTimer = 0.0f;
	std::weak_ptr<InteractiveObject> m_wpStep5Faucet;

	// ステップ6：入ったときのボーナス回数
	int m_step6BaseBonusCount = 0;
};