#include "ItemTypeEquipInventory.h"

void ItemTypeEquipInventory::UsetItem(Character* InPlayer)
{
	std::string	InputStr;

	while (true)
	{
		this->PrintItemList();
		const AItem* TargetItem = this->SelectItem();
		if (TargetItem)
		{
			if (TargetItem->GetItemType() == EItemType::Equip)
			{
				const ItemEquip*	TargetEquipItem = static_cast<const ItemEquip*>(TargetItem);
				const ItemEquip*	PrevEquipItem = TargetEquipItem->GetEquipType() == EItemEquipType::Weapon ? InPlayer->GetWeapon() : InPlayer->GetArmor();
				
				PrintScreenClear(UIOffset::GameScreen);
				if (TargetEquipItem->GetEquipClass() == EUserClass::None 
					|| TargetEquipItem->GetEquipClass() == InPlayer->GetClass())
				{
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
					printf("아이템을 장착하시겠습니까?");
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3);
					printf("장착하시려면 [Y]키를 입력해주세요.");
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 5);
					printf("괄호 안의 값은 기존 아이템 값입니다.");
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 6);
					printf("[아이템 정보]");
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 7);
					printf("이름: %s(%s)", TargetEquipItem->GetItemName().c_str(), PrevEquipItem ? PrevEquipItem->GetItemName().c_str() : "X");
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 8);
					printf("장착 레벨: %d(%d)", TargetEquipItem->GetItemLevel(), PrevEquipItem ? PrevEquipItem->GetItemLevel() : 0);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 9);
					printf("체력 증가량: %.1f(%.1f)", TargetEquipItem->GetItemHP(), PrevEquipItem ? PrevEquipItem->GetItemHP() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 10);
					printf("마나 증가량: %.1f(%.1f)", TargetEquipItem->GetItemMP(), PrevEquipItem ? PrevEquipItem->GetItemMP() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 11);
					printf("체력 회복 증가량: %.1f(%.1f)", TargetEquipItem->GetItemHPRecover(), PrevEquipItem ? PrevEquipItem->GetItemHPRecover() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 12);
					printf("마나 회복 증가량: %.1f(%.1f)", TargetEquipItem->GetItemMPRecover(), PrevEquipItem ? PrevEquipItem->GetItemMPRecover() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 13);
					printf("방어력 증가량: %.1f(%.1f)", TargetEquipItem->GetItemDefense(), PrevEquipItem ? PrevEquipItem->GetItemDefense() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 14);
					printf("데미지 증가량: %.1f(%.1f)", TargetEquipItem->GetItemAttackDamage(), PrevEquipItem ? PrevEquipItem->GetItemAttackDamage() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 15);
					printf("치명타 데미지 증가량: %.1f(%.1f)", TargetEquipItem->GetItemCriticalDamage(), PrevEquipItem ? PrevEquipItem->GetItemCriticalDamage() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 16);
					printf("치명타 확률 증가량: %.1f(%.1f)", TargetEquipItem->GetItemCriticalRate(), PrevEquipItem ? PrevEquipItem->GetItemCriticalRate() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 17);
					printf("회피력 증가량: %.1f(%.1f)", TargetEquipItem->GetItemEvasion(), PrevEquipItem ? PrevEquipItem->GetItemEvasion() : 0.0f);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 18);
					printf("속도 증가량: %d(%d)", TargetEquipItem->GetItemSpeed(), PrevEquipItem ? PrevEquipItem->GetItemSpeed() : 0);
					MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
					//std::string	TmpStr;
					std::getline(std::cin, InputStr);
					if (IsYes(InputStr))
					{
						TargetEquipItem->Equip(InPlayer);
						PrintScreenClear(UIOffset::GamePrompt);
						MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
						printf("%s를 사용했습니다!", TargetEquipItem->GetItemName().c_str());
						if (PrevEquipItem != nullptr)
						{
							PrevEquipItem->UnEquip(InPlayer);
							this->AddItem(PrevEquipItem);
						}
						TargetEquipItem->Equip(InPlayer);
						this->GetItem(TargetItem);
					}
				}
				else
				{
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("착용할 수 없는 아이템입니다.");
				}
				InPlayer->PrintStatMini();
			}
			else
				MyErrLog("Error: ItemTypeEquipInventory::SelectItem 잘 못된 아이템이 등록되었습니다.[" + TargetItem->GetItemName() + "]\n");
		}
		else
			break;
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::string	TmpStr;
		std::getline(std::cin, TmpStr);
	}
}
