// Scientific Ways

#include "Framework/IDGraphStructureHelpers.h"
//
//template<typename LinkDataType, typename FirstVertexDataType, typename SecondVertexDataType>
//LinkDataType* UIDGraphStructureFunctionLibrary::CreateLinkData(FirstVertexDataType* InFirstVertexData, SecondVertexDataType* InSecondVertexData)
//{
//	InFirstVertexData->LinksNum++;
//	
//	InSecondVertexData->LinksNum++;
//	
//	return new LinkDataType(InFirstVertexData, InSecondVertexData);
//}
//
//template<typename LinkDataType>
//void UIDGraphStructureFunctionLibrary::DeleteLinkData(LinkDataType* InLinkData)
//{
//	InLinkData->FirstVertex->LinksNum--;
//
//	InLinkData->SecondVertex->LinksNum--;
//
//	delete InLinkData;
//}
//
//template<typename FirstVertexType, typename LinkDataArrayType>
//bool UIDGraphStructureFunctionLibrary::DeleteLinksByFirstVertex(FirstVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray)
//{
//	bool bRemovedSomething = false;
//
//	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
//	{
//		if (InLinkDataArray[i]->FirstVertex == InVertex)
//		{
//			/*if (InBeforeDeleteLinkExecution)
//			{
//				InBeforeDeleteLinkExecution(InLinkDataArray[i]);
//			}*/
//			InLinkDataArray[i]->LinksNum--;
//
//			delete InLinkDataArray[i];
//
//			InLinkDataArray[i] = nullptr;
//
//			InLinkDataArray.RemoveAtSwap(i);
//
//			i--;
//
//			bRemovedSomething = true;
//		}
//	}
//	return bRemovedSomething;
//}
//
//template<typename SecondVertexType, typename LinkDataArrayType>
//bool UIDGraphStructureFunctionLibrary::DeleteLinksBySecondVertex(SecondVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray)
//{
//	bool bRemovedSomething = false;
//
//	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
//	{
//		if (InLinkDataArray[i]->SecondVertex == InVertex)
//		{
//			/*if (InBeforeDeleteLinkExecution)
//			{
//				InBeforeDeleteLinkExecution(InLinkDataArray[i]);
//			}*/
//			InLinkDataArray[i]->LinksNum--;
//
//			delete InLinkDataArray[i];
//
//			InLinkDataArray[i] = nullptr;
//
//			InLinkDataArray.RemoveAtSwap(i);
//
//			i--;
//
//			bRemovedSomething = true;
//		}
//	}
//	return bRemovedSomething;
//}
//
//template<typename FirstVertexType, typename LinkDataArrayType>
//bool UIDGraphStructureFunctionLibrary::FindLinksByFirstVertex(const FirstVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray, TFunction<bool(LinkDataArrayType)> InPredicate)
//{
//	OutFoundLinkDataArray.Reset();
//
//	bool bFoundSomething = false;
//
//	for (LinkDataArrayType LinkData : InLinkDataArray)
//	{
//		if (InPredicate && !InPredicate(LinkData)) continue;
//
//		if (LinkData->FirstVertex == InVertex)
//		{
//			OutFoundLinkDataArray.Add(LinkData);
//
//			bFoundSomething = true;
//		}
//	}
//	return bFoundSomething;
//}
//
//template<typename SecondVertexType, typename LinkDataArrayType>
//bool UIDGraphStructureFunctionLibrary::FindLinksBySecondVertex(const SecondVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray, TFunction<bool(LinkDataArrayType)> InPredicate)
//{
//	OutFoundLinkDataArray.Reset();
//
//	bool bFoundSomething = false;
//
//	for (LinkDataArrayType LinkData : InLinkDataArray)
//	{
//		if (InPredicate && !InPredicate(LinkData)) continue;
//
//		if (LinkData->SecondVertex == InVertex)
//		{
//			OutFoundLinkDataArray.Add(LinkData);
//
//			bFoundSomething = true;
//		}
//	}
//	return bFoundSomething;
//}
//
//template<typename FirstVertexType, typename SecondVertexType, typename LinkDataArrayType>
//bool UIDGraphStructureFunctionLibrary::FindLinks(const FirstVertexType* InFirstVertex, const SecondVertexType* InSecondVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray, TFunction<bool(LinkDataArrayType)> InPredicate)
//{
//	OutFoundLinkDataArray.Reset();
//
//	bool bFoundSomething = false;
//
//	for (LinkDataArrayType LinkData : InLinkDataArray)
//	{
//		if (InPredicate && !InPredicate(LinkData)) continue;
//
//		if (LinkData->FirstVertex == InFirstVertex && LinkData->SecondVertex == InSecondVertex)
//		{
//			OutFoundLinkDataArray.Add(LinkData);
//
//			bFoundSomething = true;
//		}
//	}
//	return bFoundSomething;
//}
//
//template<typename FirstVertexType, typename LinkDataArrayType>
//LinkDataArrayType& UIDGraphStructureFunctionLibrary::FindFirstLinkByFirstVertex(const FirstVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TFunction<bool(LinkDataArrayType)> InPredicate)
//{
//	for (LinkDataArrayType LinkData : InLinkDataArray)
//	{
//		if (InPredicate && !InPredicate(LinkData)) continue;
//
//		if (LinkData->SecondVertex == InVertex)
//		{
//			return LinkData;
//		}
//	}
//	return nullptr;
//}
//
//template<typename SecondVertexType, typename LinkDataArrayType>
//LinkDataArrayType& UIDGraphStructureFunctionLibrary::FindFirstLinkBySecondVertex(const SecondVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TFunction<bool(LinkDataArrayType)> InPredicate)
//{
//	for (LinkDataArrayType LinkData : InLinkDataArray)
//	{
//		if (InPredicate && !InPredicate(LinkData)) continue;
//
//		if (LinkData->FirstVertex == InVertex)
//		{
//			return LinkData;
//		}
//	}
//	return nullptr;
//}
