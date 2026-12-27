# راهنمای کاربر BDFR Interactive AI

نسخه هدف: Unreal Engine 5.8

## ۱. نصب پلاگین

1. پوشه پلاگین `BDFR_InteractiveAI` را داخل پوشه `Plugins` پروژه میزبان قرار دهید.
2. در صورت استفاده از C++، فایل‌های پروژه را در صورت نیاز دوباره تولید کنید.
3. پروژه را با همان نصب Unreal Engine 5.8 کامپایل کنید.
4. پلاگین **BDFR Interactive AI** را از پنجره Plugins فعال و Editor را Restart کنید.

Commit موفق در GitHub به معنی کامپایل موفق نیست. پیش از استفاده در محصول، پلاگین باید با نسخه دقیق Engine پروژه Build و آزمایش شود.

## ۲. افزودن Componentها به NPC

برای Blueprint یا کلاس C++ مربوط به NPC این Componentها را اضافه کنید:

- `BDFRIdentityComponent`
- `BDFRPersonalityComponent`
- `BDFRSocialReactionComponent`

این Componentها به کلاس Character خاص یا ALS وابسته نیستند.

## ۳. تنظیم نام و هویت

1. یک Primary Data Asset از نوع `BDFRNameDatabase` بسازید.
2. فیلدهای `CultureId`، `GivenNames`، `FamilyNames` و در صورت نیاز `Nicknames` را پر کنید.
3. قانون `bInheritFamilyNameFromParentA` را مطابق فرهنگ نام‌گذاری بازی تنظیم کنید.
4. هنگام ساخت NPC جدید، تابع `GenerateIdentity(Database)` را اجرا کنید.
5. برای NPC فرزند، تابع `InitializeChildIdentity(Database, ParentA, ParentB)` را با رکورد هویت دو والد فراخوانی کنید.

برای کلید یکتا از `PersistentId` استفاده کنید. نام نمایشی الزاماً یکتا نیست.

### ذخیره و بازیابی

رکورد `FBDFRIdentityRecord` را در سیستم SaveGame یا Persistence بازی ذخیره کنید. هنگام ساخت مجدد Actor، رکورد ذخیره‌شده را با `SetIdentity` بازیابی کنید. خود Component فایل ذخیره نمی‌کند و پس از حذف داده توسط بازی میزبان، به‌تنهایی امکان بازیابی ندارد.

## ۴. تنظیم شخصیت

1. یک Primary Data Asset از نوع `BDFRPersonalityProfile` بسازید.
2. ویژگی‌های Aggression، Sociability، Shyness، Confidence، Suspicion، Patience و Curiosity را تنظیم کنید.
3. Asset را به `BDFRPersonalityComponent` NPC اختصاص دهید.

برای وضعیت‌های موقت مثل ترس، خشم یا افزایش هوشیاری از `ApplyTemporaryModifier` استفاده کنید. Social Reactions همین ویژگی‌های شخصیت را می‌خواند و مدل شخصیت جداگانه‌ای نمی‌سازد.

## ۵. اتصال تشخیص نگاه

بازی میزبان باید تشخیص دهد دوربین بازیکن واقعاً به NPC نگاه می‌کند یا نه. قوانین دوربین و در صورت نیاز Line of Sight باید توسط خود بازی بررسی شوند.

تابع زیر را روی Social Reaction Component مربوط به NPC فراخوانی کنید:

`ReportGaze(Observer, bIsLookingAtNPC, Distance, DeltaSeconds)`

برای شروع، فراخوانی با Timer حدود ۵ تا ۱۰ بار در ثانیه مناسب است؛ سپس بر اساس پروفایل عملکرد بازی تنظیم کنید.

Component مدت نگاه پیوسته، فاصله، تکرار خیره‌شدن و ویژگی‌های شخصیت را ارزیابی می‌کند و Delegate به نام `OnSocialReaction` را اجرا می‌کند.

## ۶. اتصال رفتارهای غیرعادی

سیستم تشخیص حرکت در بازی میزبان می‌تواند این رویدادها را گزارش کند:

- `ReportRepeatedJump(Observer, CountInWindow)`
- `ReportUnusualMovement(Observer, AnomalyScore)`

تشخیص زیگزاگ، چرخیدن مکرر، پرش یا خم‌شدن تکراری، تعقیب NPC و نقض حریم شخصی در لایه بازی میزبان انجام می‌شود. نتیجه به‌صورت امتیاز ناهنجاری به BDFR ارسال می‌شود.

## ۷. نمایش واکنش‌ها

Delegate با نام `OnSocialReaction` را در Blueprint یا Adapter پروژه میزبان Bind کنید. هر مقدار Enum را به دیالوگ، انیمیشن صورت، چرخش سر، ژست، حرکت یا Navigation بازی نگاشت کنید.

BDFR تصمیم و رویداد واکنش را ارائه می‌کند؛ در این نسخه دیالوگ صوتی، Animation Montage یا سیستم خودکار مسیریابی برای ترک منطقه ارائه نمی‌شود.

## ۸. خانواده و داده‌های Open World

بازی دارای شجره‌نامه یا شبیه‌سازی نسل‌ها باید شناسه پایدار NPCها و داده والدین، روابط و رویدادهای جهان را از طریق Adapter اختصاصی در اختیار BDFR قرار دهد. بازی خطی می‌تواند این اتصال را کاملاً غیرفعال بگذارد. BDFR ساختار داخلی یا خصوصی بازی دیگر را خودکار نمی‌خواند.

## ۹. محدودیت‌های نسخه فعلی

- یکتایی نام انسانی تضمین نمی‌شود؛ GUID شناسه یکتا است.
- پایداری هویت به اتصال SaveGame در بازی میزبان نیاز دارد.
- وراثت نام خانوادگی یک قانون ساده و قابل تنظیم است، نه شبیه‌سازی ژنتیک.
- داده نگاه از بازی میزبان می‌آید؛ تشخیص خودکار دوربین بازیکن در این نسخه وجود ندارد.
- برای دیالوگ، انیمیشن و حرکت واقعی باید Delegate واکنش به سیستم‌های بازی متصل شود.
- در زمان به‌روزرسانی فایل‌های GitHub، Build واقعی Unreal Engine 5.8 اجرا نشده است؛ پیش از Merge یا انتشار، کامپایل و تست الزامی است.

## مستندات مرتبط

- [NPC Identity, Personality & Social Reactions](docs/NPC_IDENTITY_PERSONALITY_SOCIAL.md)
- [Architecture](docs/ARCHITECTURE.md)
- [English User Guide](USER_GUIDE.md)
