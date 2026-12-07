#import <Foundation/Foundation.h>
#import <TradPlusAds/TPPlatformLimit.h>

NS_ASSUME_NONNULL_BEGIN

/// 指定广告平台在一次开发者手动加载中的请求方式。
typedef NS_ENUM(NSInteger, TPPlatformRequestMode) {
    /// 本轮跳过该平台的新广告请求、竞价和 Token 预热。
    TPPlatformRequestModeBlockAll,
    /// 本轮跳过该平台的新广告请求和竞价，仅为符合条件的 S2S 广告源异步获取 Token。
    TPPlatformRequestModeTokenOnly,
};

/// 单次手动加载使用的平台请求规则。
///
/// @note 【使用说明】用 TPAdLoadOptionsBuilder 按平台设置规则，调用 build 后将结果传给加载接口的 options 参数。
/// 两种模式都会跳过指定平台本轮的新广告请求和竞价。
/// 被跳过的 C2S 和 S2S 竞价源会依次触发 BidStart 和带屏蔽错误的 BidEnd。
/// - TPPlatformRequestModeBlockAll：同时跳过该平台的 Token 预热。
/// - TPPlatformRequestModeTokenOnly：仅为符合条件的 S2S 广告源异步预热 Token。
///
/// 未设置的平台按常规策略加载。已有且仍有效的广告缓存可继续展示，包括被屏蔽平台的缓存。
/// 下次手动加载若要沿用规则，需再次传入 options。调用原加载接口、传 nil 或传空规则均使用常规策略。
@interface TPAdLoadOptions : NSObject
/// 键为 TPPlatformID，值为 TPPlatformRequestMode，均以 NSNumber 表示。未设置的平台沿用常规加载策略。
@property (nonatomic, copy, readonly) NSDictionary<NSNumber *, NSNumber *> *platformModes;
@end

/// 按广告平台构建一次手动加载的规则。
///
/// @note 【使用示例】本次加载 Banner 时，仅预热符合条件的 Meta S2S Token，其他平台按常规策略加载。
/// @code
/// TPAdLoadOptionsBuilder *builder = [[TPAdLoadOptionsBuilder alloc] init];
/// [builder setMode:TPPlatformRequestModeTokenOnly forPlatform:TPPlatformID_Meta];
/// [banner loadAdWithSceneId:nil options:[builder build]];
/// @endcode
@interface TPAdLoadOptionsBuilder : NSObject
/// 按 iOS 平台 ID 设置规则，重复设置时以后一次为准。
- (void)setMode:(TPPlatformRequestMode)mode forPlatform:(TPPlatformID)platform;
/// 生成独立快照，后续修改 Builder 不影响已生成的规则。
- (TPAdLoadOptions *)build;
@end

NS_ASSUME_NONNULL_END
