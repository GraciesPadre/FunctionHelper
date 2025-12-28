#include <functional>
#include <iostream>
#include <memory>
#include <string>

typedef void (*callbackHandler)(void*);
// using callbackHandler = void (*)(void*);

struct Notification {
    explicit Notification(std::string title) : title(std::move(title)) {}
    [[nodiscard]] std::string getTitle() const { return title; }
private:
    std::string title;
};

struct FunctionHelper {
    using Fn = std::function<void(const Notification*)>;

    FunctionHelper(std::unique_ptr<Notification> n, Fn f)
        : notification(std::move(n)), theFunction(std::move(f)) {}

    static void run(void* data) {
        // Take ownership and ensure deletion even if theFunction throws.
        const std::unique_ptr<FunctionHelper> self(static_cast<FunctionHelper*>(data));
        self->theFunction(self->notification.get());
    }

private:
    std::unique_ptr<Notification> notification;
    Fn theFunction;
};

void PostNotification(const callbackHandler handler, void* handlerData) {
    handler(handlerData);
}

int main() {
    std::string capturedText{"from su padre"};

    auto* functionHelper = new FunctionHelper{
        std::make_unique<Notification>("Hello Gracie"),
        [capturedText](const Notification* notification) {
            std::cout << notification->getTitle() << " " << capturedText << "\n";
        }
    };

    PostNotification(&FunctionHelper::run, functionHelper);
}