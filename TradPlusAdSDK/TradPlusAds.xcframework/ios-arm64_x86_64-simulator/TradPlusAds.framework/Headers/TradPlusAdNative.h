//
//  TradPlusAdNative.h
//  TradPlusAds
//
//  Created by xuejun on 2021/7/22.
//  Copyright © 2021 ms-mac. All rights reserved.
//

#import <TradPlusAds/TPAdLoadOptions.h>
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <TradPlusAds/TradPlusNativeRenderer.h>
#import <TradPlusAds/MsCommon.h>
#import <TradPlusAds/TradPlusAdNativeObject.h>
#import <TradPlusAds/TPContentSignals.h>

NS_ASSUME_NONNULL_BEGIN

@protocol TradPlusADNativeDelegate;

@interface TradPlusAdNative : NSObject


/// 设置广告位ID
/// @param adUnitID  广告位ID
- (void)setAdUnitID:(NSString *)adUnitID;

/// 加载广告
- (void)loadAd;

/// 手动加载原生广告，可为本轮指定广告平台的请求方式。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAdWithOptions:(nullable TPAdLoadOptions *)options;
- (void)loadAdWithMaxWaitTime:(NSTimeInterval)maxWaitTime;

/// 手动加载原生广告，可为本轮指定广告平台的请求方式。
/// @param maxWaitTime 等待加载结果的时长（秒）。到时若仍在等待且有可用缓存，可回调加载成功，无可用缓存时继续等待加载结果。
///   传 0 使用广告位配置。已调用 openAutoLoadCallback 时忽略此参数。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAdWithMaxWaitTime:(NSTimeInterval)maxWaitTime options:(nullable TPAdLoadOptions *)options;

/// 加载广告并设置缓存个数
/// @param adsCount 缓存个数
- (void)loadAds:(NSInteger)adsCount;

/// 手动加载原生广告，并设置目标缓存数量和本轮的平台请求规则。
/// @param adsCount 目标缓存数量。传正整数指定数量，传 0 或负数使用广告位配置。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAds:(NSInteger)adsCount options:(nullable TPAdLoadOptions *)options;
- (void)loadAds:(NSInteger)adsCount maxWaitTime:(NSTimeInterval)maxWaitTime;

/// 手动加载原生广告，并设置目标缓存数量和本轮的平台请求规则。
/// @param adsCount 目标缓存数量。传正整数指定数量，传 0 或负数使用广告位配置。
/// @param maxWaitTime 等待加载结果的时长（秒）。到时若仍在等待且有可用缓存，可回调加载成功，无可用缓存时继续等待加载结果。
///   传 0 使用广告位配置。已调用 openAutoLoadCallback 时忽略此参数。
/// @param options 使用 TPAdLoadOptionsBuilder 按平台设置，仅用于本轮手动加载。传 nil 或空规则时按常规策略加载。
///   - TPPlatformRequestModeBlockAll：跳过指定平台的新广告请求、竞价及 Token 预热。
///   - TPPlatformRequestModeTokenOnly：同样跳过新广告请求和竞价，仅为符合条件的 S2S 广告源异步预热 Token。
///   未设置的平台照常加载，已缓存且仍有效的广告可继续展示。
- (void)loadAds:(NSInteger)adsCount maxWaitTime:(NSTimeInterval)maxWaitTime options:(nullable TPAdLoadOptions *)options;



/// 显示广告
/// @param renderingViewClass renderingViewClass
/// @param subView 渲染后会添加到此view上
/// @param sceneId 场景ID 没有则设置为nil
- (void)showADWithRenderingViewClass:(Class)renderingViewClass
                             subview:(UIView *)subView
                             sceneId:(nullable NSString *)sceneId;

/// 显示广告
/// @param renderer 自定义renderer
/// @param subView 渲染后会添加到此view上
/// @param sceneId 场景ID 没有则设置为nil
- (void)showADWithNativeRenderer:(TradPlusNativeRenderer *)renderer
                         subview:(UIView *)subView
                         sceneId:(nullable NSString *)sceneId;

/// 进入广告场景
/// @param sceneId 场景ID 没有则设置为nil
- (void)entryAdScenario:(nullable NSString *)sceneId;

/// 设置模版渲染的尺寸 需要在load之前设置
/// Mintegral Pangle GDTMob KuaiShou 的模版渲染需要设置
/// @param size 尺寸
- (void)setTemplateRenderSize:(CGSize)size;

- (void)openAutoLoadCallback;

// v9.7.0新增
// 用于移除当前展示的原生广告对象的引用
- (void)clear;

//用于开发者在广告展示前设置透传的自定义数据，SDK将在展示后的相关回调中返回。
//开发者可通过 key：customAdInfo 获取。adInfo[@"customAdInfo"]
@property (nonatomic, strong)NSDictionary *customAdInfo;

///设置模版渲染的布局方式 默认 TPTemplateContentModeScaleToFill
@property (nonatomic,assign)TPTemplateContentMode templateContentMode;

/// 当设置为YES时Loaded通知将会在图片资源全部下载成功后才会通知
@property (nonatomic,assign)BOOL finishDownload;
@property (nonatomic, strong) NSString *segmentTag; //TradPlus后台 中介组 tag
@property (nonatomic, strong) NSDictionary *dicCustomValue;

@property (nonatomic,readonly)BOOL isAdReady;
///已缓存广告数量
@property (nonatomic,readonly)NSInteger readyAdCount;
@property (nonatomic, readonly) NSString *unitID;

@property (nonatomic,weak) id <TradPlusADNativeDelegate> delegate;

///返回下一个Ready的AD信息 无广告时返回nil
- (nullable NSDictionary *)getReadyAdInfo;

///返回当前显示的AD信息
- (nullable NSDictionary *)getCurrentAdInfo;

///获取一个已缓存广告,获取后此广告会从缓存中移除，无广告时返回nil
- (nullable TradPlusAdNativeObject *)getReadyNativeObject;

//用户设置本地配置
@property (nullable,nonatomic, strong)NSDictionary *localParams;

/// 设置当前广告位 TTD Content Signals，须在 loadAd 之前调用
- (void)setContentSignals:(nullable TPContentSignals *)signals;
/// 清除当前广告位 Content Signals（回退使用全局配置）
- (void)clearContentSignals;
@end

@protocol TradPlusADNativeDelegate <NSObject>

///AD加载完成 首个广告源加载成功时回调 一次加载流程只会回调一次
- (void)tpNativeAdLoaded:(NSDictionary *)adInfo;

///AD展现
- (void)tpNativeAdImpression:(NSDictionary *)adInfo;

///AD展现失败
- (void)tpNativeAdShow:(NSDictionary *)adInfo didFailWithError:(NSError *)error;

///AD被点击
- (void)tpNativeAdClicked:(NSDictionary *)adInfo;

@optional

///AD加载失败
///tpNativeAdOneLayerLoad:didFailWithError：返回三方源的错误信息
- (void)tpNativeAdLoadFailWithError:(NSError *)error;
///v11.8.0新增,同tpNativeAdLoadFailWithError:,两个回调任选其一
- (void)tpNativeAdLoadFailWithError:(NSError *)error adInfo:(NSDictionary *)adInfo;

///为三方提供rootviewController 用于点击广告后的操作
- (nullable UIViewController *)viewControllerForPresentingModalView;

///v7.6.0+新增 开始加载流程
- (void)tpNativeAdStartLoad:(NSDictionary *)adInfo;

///当每个广告源开始加载时会都会回调一次。
///v7.6.0+新增。替代原回调接口：tpNativeAdLoadStart:(NSDictionary *)adInfo;
- (void)tpNativeAdOneLayerStartLoad:(NSDictionary *)adInfo;

///v8.7.0+新增
///调用load之后如果收到此回调，说明广告位仍处于加载状态，无法触发新的一轮广告加载。
- (void)tpNativeAdIsLoading:(NSDictionary *)adInfo;

///AD被关闭
- (void)tpNativeAdClose:(NSDictionary *)adInfo;

///bidding开始
- (void)tpNativeAdBidStart:(NSDictionary *)adInfo;

///bidding结束 error = nil 表示成功
- (void)tpNativeAdBidEnd:(NSDictionary *)adInfo error:(nullable NSError *)error;

///当每个广告源加载成功后会都会回调一次。
- (void)tpNativeAdOneLayerLoaded:(NSDictionary *)adInfo;

///当每个广告源加载失败后会都会回调一次，返回三方源的错误信息
- (void)tpNativeAdOneLayerLoad:(NSDictionary *)adInfo didFailWithError:(NSError *)error;

///加载流程全部结束
- (void)tpNativeAdAllLoaded:(BOOL)success;
///v11.8.0新增,同tpNativeAdAllLoaded:,两个回调任选其一
- (void)tpNativeAdAllLoaded:(BOOL)success adInfo:(NSDictionary *)adInfo;

///视频贴片类型播放完成回调 v6.8.0+
- (void)tpNativePasterDidPlayFinished:(NSDictionary *)adInfo;

///开始播放 v7.8.0+
- (void)tpNativeAdVideoPlayStart:(NSDictionary *)adInfo;

///播放结束 v7.8.0+
- (void)tpNativeAdVideoPlayEnd:(NSDictionary *)adInfo;

///dislike v9.4.0+ 当前支持穿山甲，Gromore，百度，快手，Sigmob平台
///tpNativeAdDisLikeInfo 会替代这些平台的 tpNativeAdClose回调，如无特殊需求可以不设置。
///dislikeInfo[@"dislikeInfo"]：三方源返回的dislike信息
///dislikeInfo[@"dislikeObject"]：三方源返回的对象信息，可能为nil
- (void)tpNativeAdDisLikeInfo:(NSDictionary *)dislikeInfo adInfo:(NSDictionary *)adInfo;

///以下回调接口已废弃v7.6.0+
- (void)tpNativeAdBidEnd:(NSDictionary *)adInfo success:(BOOL)success DEPRECATED_MSG_ATTRIBUTE("Please use tpNativeAdBidEnd:error:");
- (void)tpNativeAdLoadStart:(NSDictionary *)adInfo DEPRECATED_MSG_ATTRIBUTE("Please use tpNativeAdOneLayerStartLoad:");

@end

NS_ASSUME_NONNULL_END
