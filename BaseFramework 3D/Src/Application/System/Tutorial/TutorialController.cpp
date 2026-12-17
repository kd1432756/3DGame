#include "TutorialController.h"

#include "../../Scene/GameScene/GameScene.h"

#include "../../GameObject/Character/Player/Player.h"
#include "../../GameObject/Character/Enemy/Neighbor/Neighbor.h"
#include "../../GameObject/Character/Enemy/Police/Police.h"

#include "../../GameObject/Object/StaticMeshObject/Item/Item.h"
#include "../../GameObject/Object/StaticMeshObject/InteractiveObject/InteractiveObject.h"
#include "../../GameObject/Object/StaticMeshObject/InteractiveObject/Flower/Flower.h"
#include "../../GameObject/Object/StaticMeshObject/InteractiveObject/WoodenFence/WoodenFence.h"
#include "../../GameObject/Object/StaticMeshObject/InteractiveObject/PaintCan/PaintCan.h"
#include "../../GameObject/Object/StaticMeshObject/InteractiveObject/Faucet/Faucet.h"

#include "../../GameObject/UI/TutorialUI/TutorialUI.h"

void TutorialController::Init()
{
	const auto bgm = KdAudioManager::Instance().Play("Asset/Sound/BGM/GameBGM.wav", true);
	if (bgm)
	{
		bgm->SetVolume(0.1f);
	}
}

void TutorialController::SetNeighbor(const std::shared_ptr<Neighbor>& neighbor)
{
	if (neighbor)
	{
		m_neighbors.push_back(neighbor);
	}
}

void TutorialController::SetPolice(const std::shared_ptr<Police>& police)
{
	if (police)
	{
		m_police.push_back(police);
	}
}

std::shared_ptr<Neighbor> TutorialController::GetActorNeighbor() const
{
	if (m_neighbors.empty()) return nullptr;
	return m_neighbors.front();
}

void TutorialController::StartTutorial()
{

	// Neighborをスクリプト制御にする
	for (const auto& neighbor : m_neighbors)
	{
		if (neighbor)
		{
			neighbor->SetScriptedMode(true);
		}
	}

	// Policeをチュートリアルモードにする
	for (const auto& police : m_police)
	{
		if (police)
		{
			police->SetTutorialMode(true);
		}
	}

	BuildSteps();

	m_isStarted = true;

	EnterStep(0);
}

void TutorialController::Update()
{
	if (!m_isStarted || m_isFinished) return;

	// Xキースキップ
	if ((GetAsyncKeyState('X') & 0x0001) != 0)
	{
		SkipTutorial();
		return;
	}

	UpdateCurrentStep();

	// 終了フェード
	if (m_isFinishing)
	{
		auto ui = m_wpUI.lock();

		if (!ui || ui->IsFadeFinished())
		{
			// 初回だけチュートリアルを出す
			SceneManager::Instance().MarkTutorialCompleted();

			// 本編はStage1
			SceneManager::Instance().SetStage(SceneManager::StageType::Stage1);
			SceneManager::Instance().SetSceneScale(0.2f);

			// LoadingSceneへ
			SceneManager::Instance().SetNextScene(SceneManager::SceneType::Loading);

			m_isFinished = true;
		}
		return;
	}
}

void TutorialController::SkipTutorial()
{
	if (m_isFinished) return;

	if (m_currentStep >= 0 && m_currentStep < static_cast<int>(m_steps.size()))
	{
		OnExitStep(m_currentStep);
	}

	FinishTutorial();
}

void TutorialController::FinishTutorial()
{
	if (m_isFinished || m_isFinishing) return;

	// 終了フェードを開始する（終わったら Update() がシーンを切り替える）
	m_isFinishing = true;

	if (auto ui = m_wpUI.lock())
	{
		ui->StartFadeOut();
	}
}

void TutorialController::EnterStep(int index)
{
	m_currentStep = index;
	m_stepTimer = 0.0f;
	m_stepDoneDelay = 0.0f;

	OnEnterStep(m_currentStep);

	// まとめステップは OnEnterStep() が表示まで行う
	if (auto ui = m_wpUI.lock())
	{
		if (!ui->IsSummary())
		{
			ShowCurrentStep(false);
		}
	}
}

void TutorialController::ShowCurrentStep(bool strongHint)
{
	auto ui = m_wpUI.lock();
	if (!ui) return;

	const TutorialStep& step = m_steps[m_currentStep];

	ui->ShowStep(
		step.text,
		strongHint ? step.strongHint : step.hint,
		step.description,
		m_currentStep + 1,
		static_cast<int>(m_steps.size()));
}

void TutorialController::UpdateCurrentStep()
{
	if (m_currentStep < 0 || m_currentStep >= static_cast<int>(m_steps.size())) return;

	const TutorialStep& step = m_steps[m_currentStep];

	m_stepTimer += 1.0f / 60.0f;

	if (step.timeoutSeconds > 0.0f &&
		m_stepTimer >= step.timeoutSeconds)
	{
		ShowCurrentStep(true);
	}

	if (m_stepDoneDelay > 0.0f)
	{
		m_stepDoneDelay -= 1.0f / 60.0f;

		if (m_stepDoneDelay <= 0.0f)
		{
			AdvanceStep();
		}

		return;
	}

	if (IsCurrentStepDone())
	{
		if (auto ui = m_wpUI.lock())
		{
			ui->SetStepDone(true);
		}

		if (const auto se = KdAudioManager::Instance().Play("Asset/Sound/SE/Success.wav"))
		{
			se->SetVolume(0.2f);
		}

		m_stepDoneDelay = kStepDoneDelay;
	}
}

void TutorialController::AdvanceStep()
{
	if (m_currentStep >= 0 && m_currentStep < static_cast<int>(m_steps.size()))
	{
		OnExitStep(m_currentStep);
	}

	++m_currentStep;

	if (m_currentStep >= static_cast<int>(m_steps.size()))
	{
		FinishTutorial();
		return;
	}

	EnterStep(m_currentStep);
}

void TutorialController::BuildSteps()
{
	m_steps.clear();

	//============================================================
	// ステップ1：移動・視点
	//============================================================

	m_steps.push_back({
		"WASDで移動してみよう",
		"マウスで見回す ／ 3m以上移動するとクリア",
		"WASDで移動、マウスで見回せる",
		"基本操作を覚えて、\n街の中を自由に移動しよう",
		60.0f
		});

	//============================================================
	// ステップ2：アイテムを拾う
	//============================================================

	m_steps.push_back({
		"テープを拾おう",
		"テープに近づいて Eキーで拾う",
		"テープに近づいて Eキーで拾うことができる",
		"アイテムを拾うと、\n修復に使用できる",
		120.0f
		});

	//============================================================
	// ステップ3：花を直す
	//============================================================

	m_steps.push_back({
		"壊れた花をテープで修復しよう",
		"花に近づいて クリックで修復開始",
		"壊れた花に近づいて クリックで修復",
		"修復することで、\nスコアを獲得できる",
		120.0f
		});

	//============================================================
	// ステップ4：フェンスを直す
	//============================================================

	m_steps.push_back({
		"木の板でフェンスを直そう",
		"木の板を拾って、壊れたフェンスを修復",
		"木の板を拾い、壊れたフェンスに クリック",
		"修復時のスキルチェックで、\n修復時間が変わる",
		120.0f
		});

	//============================================================
	// ステップ5：通報する
	// Neighbor が蛇口に向かって歩いている間に通報する
	//============================================================

	m_steps.push_back({
		"いたずら中の町の住民を通報しよう",
		"町の住民に近づいて Rキーで通報",
		"町の住民に近づき、画面に入れて Rキー",
		"通報すると警察が来て、\nいたずらを止めてくれる",
		180.0f
		});

	//============================================================
	// ステップ6：危険物を届ける
	//============================================================

	m_steps.push_back({
		"ハンマーを届け出ポイントに届けよう",
		"ハンマーを拾って、届け出ポイントで Eキー",
		"ハンマーを拾い、届け出ポイントで Eキー",
		"届けることで\nスコアボーナスを獲得",
		120.0f
		});

	//============================================================
	// ステップ7：まとめ
	//============================================================

	m_steps.push_back({
		"まとめ",
		"Enterキーで本編をはじめる",
		"Enterキーで本編をはじめる",
		"",
		0.0f
		});
}

void TutorialController::OnEnterStep(int stepId)
{
	switch (stepId)
	{
	case StepMove:
		if (const auto player = m_wpPlayer.lock())
		{
			m_step1StartPos = player->GetPos();
		}
		break;

	case StepPickTape:

		break;

	case StepRepairFlower:
		if (const auto player = m_wpPlayer.lock())
		{
			m_step3BaseRepairCount = player->GetRepairCount();
			const auto pos = player->GetPos();
			const auto flower = FindNearestObject<Flower>(pos, true);
			if (flower)
			{
				flower->SetInitialDamaged();
				player->AddDamageTarget(flower);
			}
		}
		break;

	case StepRepairFence:
		if (const auto player = m_wpPlayer.lock())
		{
			m_step4BaseRepairCount = player->GetRepairCount();
			const auto pos = player->GetPos();
			const auto fence = FindNearestObject<WoodenFence>(pos, true);
			if (fence)
			{
				fence->SetInitialDamaged();
				player->AddDamageTarget(fence);
			}
		}
		break;

	case StepReport:
		if (const auto player = m_wpPlayer.lock())
		{
			m_step5BaseReportCount = player->GetReportCount();
			player->ResetReportCooldown();
			m_step5RetryTimer = 0.0f;
			const auto pos = player->GetPos();
			const auto faucet = FindNearestObject<Faucet>(pos, true);
			m_wpStep5Faucet = faucet;
			if (faucet)
			{
				const auto neighbor = GetActorNeighbor();
				if (neighbor)
				{
					neighbor->ForcePrankTarget(faucet, kWrenchItemPath);
				}
			}
		}
		break;

	case StepDeliver:
		// ここに書く：入ったときのボーナス数を記録する（m_step6BaseBonusCount）
		if (const auto player = m_wpPlayer.lock())
		{
			m_step6BaseBonusCount = player->GetRepairBonusCount();
		}
		break;

	case StepSummary:
		if (auto ui = m_wpUI.lock())
		{
			ui->ShowSummary({
					"まとめ",
					"朝6時から夜10時まで、街を直してスコアを稼ごう",
					"壊れた物は、合うアイテムで修復しよう",
					"いたずら中の住民は通報して、警察に止めてもらおう",
					"危険なアイテムを届けると、修復ボーナスアップ！",
					"壊れた物を放置すると、スコアが減ってしまう",
					"Enterキーで本編スタート！",
				});
		}
		break;

	default:
		break;
	}
}

void TutorialController::OnExitStep(int stepId)
{
	switch (stepId)
	{
	case StepMove:

		break;

	case StepPickTape:

		break;

	case StepRepairFlower:

		break;

	case StepRepairFence:

		break;

	case StepReport:

		break;

	case StepDeliver:

		break;

	case StepSummary:

		break;

	default:
		break;
	}
}

bool TutorialController::IsCurrentStepDone()
{
	switch (m_currentStep)
	{
	case StepMove:
		if (const auto player = m_wpPlayer.lock())
		{
			const auto pos = player->GetPos();
			const float dist = (pos - m_step1StartPos).Length();
			if (dist > 3.0f * SceneManager::Instance().GetSceneScale())
			{
				return true;
			}
		}
		return false;

	case StepPickTape:
		if (const auto player = m_wpPlayer.lock())
		{
			if (HasItem(player, kTapeItemPath))
			{
				return true;
			}
		}
		return false;

	case StepRepairFlower:
		if(const auto player = m_wpPlayer.lock())
		{
			if (player->GetRepairCount() > m_step3BaseRepairCount)
			{
				return true;
			}
		}
		return false;

	case StepRepairFence:
		if (const auto player = m_wpPlayer.lock())
		{
			if (player->GetRepairCount() > m_step4BaseRepairCount)
			{
				return true;
			}
		}
		return false;

	case StepReport:
		if (const auto player = m_wpPlayer.lock())
		{
			if (player->GetReportCount() > m_step5BaseReportCount)
			{
				return true;
			}

			// 再指示する
			const auto neighbor = GetActorNeighbor();
			const auto faucet = m_wpStep5Faucet.lock();

			if (neighbor && faucet && !neighbor->IsPranking())
			{
				m_step5RetryTimer += 1.0f / 60.0f;

				if (m_step5RetryTimer >= 1.0f)
				{
					m_step5RetryTimer = 0.0f;
					player->ResetReportCooldown();
					neighbor->ForcePrankTarget(faucet, kWrenchItemPath);
				}
			}
		}
		return false;

	case StepDeliver:
		if (const auto player = m_wpPlayer.lock())
		{
			if (player->GetRepairBonusCount() > m_step6BaseBonusCount)
			{
				return true;
			}
		}
		return false;

	case StepSummary:
		if (GetAsyncKeyState(VK_RETURN) & 0x0001)
		{
			return true;
		}
		return false;

	default:
		return false;
	}
}

bool TutorialController::HasItem(const std::shared_ptr<Player>& player, const std::string& itemPath)
{
	if (!player)return false;

	// playerのインベントリにあるか
	if (player->HasInventoryItem(itemPath))
	{
		return true;
	}

	return false;
}
