// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameBoardWidget.h"
#include "KDGDiceSlotWidget.h"
#include "Components/TextBlock.h"
#include "Components/BackgroundBlur.h"
#include "Components/Button.h"

void UKDGGameBoardWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (IsValid(PlayerBoardGrid))
	{
		PlayerBoardGrid->OnColumnSelected.AddUniqueDynamic(this, &UKDGGameBoardWidget::HandlePlayerColumnSelected);
	}

    if (IsValid(RestartGameButton)) 
    {
        RestartGameButton->OnClicked.AddUniqueDynamic(this, &UKDGGameBoardWidget::HandleRestartGame);
    }
}

void UKDGGameBoardWidget::SetDiceNumbers(int32 PlayerDiceNumber, int32 AIDiceNumber)
{
	if (IsValid(PlayerDiceSlot))
	{
		PlayerDiceSlot->SetDiceFaceTexture(PlayerDiceNumber);
	}

	if (IsValid(AIDiceSlot))
	{
		AIDiceSlot->SetDiceFaceTexture(AIDiceNumber);
	}

	if (IsValid(PlayerBoardGrid))
	{
		PlayerBoardGrid->SetPendingDiceValue(PlayerDiceNumber);
	}

	if (IsValid(AIBoardGrid))
	{
		AIBoardGrid->SetPendingDiceValue(AIDiceNumber);
	}
}

void UKDGGameBoardWidget::HandleColumnUpdated(bool bIsPlayer, int32 ColumnIndex, const TArray<int32>& DiceValues)
{
	UKDGBoardGridWidget* Grid = bIsPlayer ? PlayerBoardGrid.Get() : AIBoardGrid.Get();

	if (IsValid(Grid))
	{
		Grid->UpdateColumn(ColumnIndex, DiceValues);
	}
}

void UKDGGameBoardWidget::HandleScoresUpdated(const TArray<int32>& PlayerColumnScores, const TArray<int32>& AIColumnScores, int32 PlayerTotalScore, int32 AITotalScore, bool bGameFinished)
{
    if (IsValid(PlayerBoardGrid))
    {
        PlayerBoardGrid->UpdateColumnScores(PlayerColumnScores);
        PlayerBoardGrid->SetIsEnabled(!bGameFinished);
    }

    if (IsValid(AIBoardGrid))
    {
        AIBoardGrid->UpdateColumnScores(AIColumnScores);

        // The AI board is display-only, not allow player click.
        AIBoardGrid->SetIsEnabled(false);
    }

    if (IsValid(PlayerTotalScoreText))
    {
        PlayerTotalScoreText->SetText(FText::AsNumber(PlayerTotalScore));
    }

    if (IsValid(AITotalScoreText))
    {
        AITotalScoreText->SetText(FText::AsNumber(AITotalScore));
    }

    if (!IsValid(MatchResultText))
    {
        return;
    }

    if (!bGameFinished)
    {
        MatchResultText->SetText(FText::GetEmpty());
        MatchResultText->SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    FText Outcome;

    if (PlayerTotalScore > AITotalScore)
    {
        Outcome = FText::FromString(TEXT("You win!"));
    }
    else if (PlayerTotalScore < AITotalScore)
    {
        Outcome = FText::FromString(TEXT("AI win!"));
    }
    else
    {
        Outcome = FText::FromString(TEXT("Draw!"));
    }

    const FString ResultStr = FString::Printf(TEXT("%s\nPlayer: %d | AI: %d"), *Outcome.ToString(), PlayerTotalScore, AITotalScore);

    MatchResultText->SetText(FText::FromString(ResultStr));
    MatchResultText->SetVisibility(ESlateVisibility::Visible);

    if (IsValid(BackgroundBlur)) 
    {
        BackgroundBlur->SetVisibility(ESlateVisibility::Visible);
    }
}

void UKDGGameBoardWidget::HandleRestartGame()
{
    if (IsValid(MatchResultText))
    {
        MatchResultText->SetVisibility(ESlateVisibility::Hidden);
    }
    
    if (IsValid(BackgroundBlur))
    {
        BackgroundBlur->SetVisibility(ESlateVisibility::Hidden);
    }
    
    OnGameRestarted.Broadcast();
}

void UKDGGameBoardWidget::HandlePlayerColumnSelected(int32 ColumnIndex)
{
	OnPlayerColumnSelected.Broadcast(ColumnIndex);
}
