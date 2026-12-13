#pragma once

struct InventoryItem
{
	std::string itemPath;

	bool IsEmpty() const
	{
		return itemPath.empty();
	}
};

class Inventory
{
public:

	// 最大所持数
	static constexpr int MaxItem = 3;

	// アイテム追加
	bool AddItem(const std::string& itemPath);

	// アイテム交換
	void ReplaceItem(int index, const std::string& itemPath);

	// アイテム削除
	void RemoveItem(int index);

	// 次のアイテム
	void SelectNext();

	// 前のアイテム
	void SelectPrev();

	// アイテム選択
	void SelectIndex(int index);

	// 今のアイテム
	const InventoryItem* GetCurrentItem() const;

	// アイテム
	const std::array<InventoryItem, MaxItem>& GetItems() const
	{
		return m_items;
	}

	// 現選択
	int GetSelectIndex() const
	{
		return m_selectIndex;
	}

	// アイテム数
	int GetItemCount() const;

	// 全部空
	bool IsEmpty() const
	{
		return GetItemCount() == 0;
	}

	// 空きがある
	bool HasEmptySlot() const
	{
		return GetItemCount() < MaxItem;
	}

	// アイテム数える
	int CountItems(const std::string& itemPath);

	// クリア
	void Clear();

private:

	std::array<InventoryItem, MaxItem> m_items;

	int m_selectIndex = -1;
};