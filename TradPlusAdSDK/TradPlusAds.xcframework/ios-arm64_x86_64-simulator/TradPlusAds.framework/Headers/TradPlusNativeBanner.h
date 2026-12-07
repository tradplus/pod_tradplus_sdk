//
//  TradPlusNativeBanner.h
//  TradPlusAds
//
//  Created by xuejun on 2021/8/20.
//  Copyright © 2021 TradPlus. All rights reserved.
//

#import <TradPlusAds/TPAdLoadOptions.h>
#import <UIKit/UIKit.h>
#import <TradPlusAds/TradPlusNativeRenderer.h>
#import <TradPlusAds/MsCommon.h>

NS_ASSUME_NONNULL_BEGIN

@protocol TradPlusADNativeBannerDelegate;

@interface TradPlusNativeBanner : UIView

/// 设置广告位ID
- (void)setAdUnitID:(NSString *)adUnitID;

///是否为自动展示模式 默认 YES
@property (nonatomic,assign)BOOL autoShow;

/// 加载广告
/// @param sceneId 广告场景 ID，未配置场景时传 nil。
- (void)loadAdWithSceneId:(nullable NSString *)sceneId;

/// 手动加载原生横幅，可为本轮指定广告平台的请求方式。
/// @param sceneId 广告场景 ID，未配置场景时传 nil。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAdWithSceneId:(nullable NSString *)sceneId options:(nullable TPAdLoadOptions *)options;

- (void)loadAdWithSceneId:(nullable NSString *)sceneId maxWaitTime:(NSTimeInterval)maxWaitTime;

/// 手动加载原生横幅，可为本轮指定广告平台的请求方式。
/// @param sceneId 广告场景 ID，未配置场景时传 nil。
/// @param maxWaitTime 原生横幅当前忽略此参数，按实际加载结果回调。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAdWithSceneId:(nullable NSString *)sceneId maxWaitTime:(NSTimeInterval)maxWaitTime options:(nullable TPAdLoadOptions *)options;

/// 展示广告
/// @param sceneId 场景ID 没有则设置为nil
- (void)showWithSceneId:(nullable NSString *)sceneId;

/// 通过指定渲染模版 展示广告
/// @param renderingViewClass renderingViewClass
/// @param sceneId 场景ID 没有则设置为nil
- (void)showWithRenderingViewClass:(Class)renderingViewClass sceneId:(nullable NSString *)sceneId;


/// 通过指定 renderer 展示广告
/// @param renderer 自定义renderer
/// @param sceneId 场景ID 没有则设置为nil
- (void)showWithRenderer:(TradPlusNativeRenderer *)renderer sceneId:(nullable NSString *)sceneId;

/// 进入广告场景
/// @param sceneId 场景ID 没有则设置为nil
- (void)entryAdScenario:(nullable NSString *)sceneId;

- (void)openAutoLoadCallback;

//用于开发者设置透传的自定义数据，SDK将在各回调的adInfo中返回。
//开发者可通过 key：customAdInfo 获取。adInfo[@"customAdInfo"]
@property (nonatomic, strong)NSDictionary *customAdInfo;

@property (nonatomic, readonly) BOOL isAdReady;
@property (nonatomic, readonly)NSString *unitID;

@property (nonatomic,weak) id <TradPlusADNativeBannerDelegate> delegate;

@property (nonatomic, strong) NSString *segmentTag; //TradPlus后台 中介组 tag
@property (nonatomic, strong) NSDictionary *dicCustomValue;

@property (nonatomic,readonly)BOOL isAutoRefresh;

//用户设置本地配置；未设置 adchoices_position 时默认右下角（TPAdChoicesPositionBottomRightCorner）
@property (nullable,nonatomic, strong)NSDictionary *localParams;
@end

@protocol TradPlusADNativeBannerDelegate <NSObject>

///AD加载完成 首个广告源加载成功时回调 一次加载流程只会回调一次
- (void)tpNativeBannerAdDidLoaded:(NSDictionary *)adInfo;

///AD加载失败
///tpNativeBannerAdOneLayerLoaded:didFailWithError：返回三方源的错误信息
- (void)tpNativeBannerAdLoadFailWithError:(NSError *)error;

///AD展现
- (void)tpNativeBannerAdImpression:(NSDictionary *)adInfo;

///AD展现失败
- (void)tpNativeBannerAdShow:(NSDictionary *)adInfo didFailWithError:(NSError *)error;

///AD被点击
- (void)tpNativeBannerAdClicked:(NSDictionary *)adInfo;

@optional

///为三方提供rootviewController 用于点击广告后的操作
- (nullable UIViewController *)viewControllerForPresentingModalView;

///v7.6.0+新增 开始加载流程
- (void)tpNativeBannerAdStartLoad:(NSDictionary *)adInfo;

///v8.7.0+新增
///调用load之后如果收到此回调，说明广告位仍处于加载状态，无法触发新的一轮广告加载。
- (void)tpNativeBannerAdIsLoading:(NSDictionary *)adInfo;

///当每个广告源开始加载时会都会回调一次。
///v7.6.0+新增。替代原回调接口：tpNativeBannerAdLoadStart:(NSDictionary *)adInfo;
- (void)tpNativeBannerAdOneLayerStartLoad:(NSDictionary *)adInfo;

///bidding开始
- (void)tpNativeBannerAdBidStart:(NSDictionary *)adInfo;

///bidding结束 error = nil 表示成功
- (void)tpNativeBannerAdBidEnd:(NSDictionary *)adInfo error:(nullable NSError *)error;

///当每个广告源加载成功后会都会回调一次。
- (void)tpNativeBannerAdOneLayerLoaded:(NSDictionary *)adInfo;

///当每个广告源加载失败后会都会回调一次，返回三方源的错误信息
- (void)tpNativeBannerAdOneLayerLoad:(NSDictionary *)adInfo didFailWithError:(NSError *)error;

///加载流程全部结束
- (void)tpNativeBannerAdAllLoaded:(BOOL)success;

///以下回调接口已废弃v7.6.0+
- (void)tpNativeBannerAdBidEnd:(NSDictionary *)adInfo success:(BOOL)success DEPRECATED_MSG_ATTRIBUTE("Please use tpNativeBannerAdBidEnd:error:");
- (void)tpNativeBannerAdLoadStart:(NSDictionary *)adInfo DEPRECATED_MSG_ATTRIBUTE("Please use tpNativeBannerAdOneLayerStartLoad:");

@end

NS_ASSUME_NONNULL_END
