#include <dpp/dpp.h>
	
const std::string BOT_TOKEN = "TOKEN_HERE";

int main() {
	dpp::cluster bot(BOT_TOKEN);
	
	bot.on_log(dpp::utility::cout_logger());
	
	bot.on_slashcommand([](const dpp::slashcommand_t& event) {
		if (event.command.get_command_name() == "ping") {
			event.reply("Pong!");
			std::cout << "Ping command received!" << std::endl;
		}
	});
	
	bot.on_ready([&bot](const dpp::ready_t& event) {
		if (dpp::run_once<struct register_bot_commands>()) {
			bot.global_command_create(dpp::slashcommand("ping", "Ping pong!", bot.me.id));
		}
		std::cout << "Bot is ready!" << std::endl;
		std::cout << "Logged in as " << bot.me.username << std::endl;
	});
	
	bot.start(dpp::st_wait);
}